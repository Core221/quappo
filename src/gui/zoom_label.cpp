#include "quappo/gui/zoom_label.hpp"
#include <iostream>

ZoomLabel::ZoomLabel(QWidget *parent)
    : QLabel(parent), keyboard_modifier_(Qt::ControlModifier), alignment_(Qt::AlignCenter),
      transformation_mode_(Qt::FastTransformation), image_(QImage()), image_rect_(QRectF()),
      panning_(false), zoom_(1.0), zoom_step_(1.2), selected_sample_index_(-1)

{
    QLabel::setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    QLabel::setMinimumSize(0, 0);
    QLabel::setAlignment(alignment_);
    QLabel::setStyleSheet("background-color: black;");
}

void ZoomLabel::clamp_viewport() {
    const QSizeF viewport_size = image_rect_.size() / zoom_;

    const double half_width = viewport_size.width() / 2.0;
    const double half_height = viewport_size.height() / 2.0;

    if (viewport_size.width() >= image_rect_.width())
        viewport_center_.setX(image_rect_.center().x());
    else
        viewport_center_.setX(std::clamp(viewport_center_.x(), image_rect_.left() + half_width,
                                         image_rect_.right() - half_width));

    if (viewport_size.height() >= image_rect_.height())
        viewport_center_.setY(image_rect_.center().y());
    else
        viewport_center_.setY(std::clamp(viewport_center_.y(), image_rect_.top() + half_height,
                                         image_rect_.bottom() - half_height));
}

void ZoomLabel::drawViewport(QPainter &painter) {
    if (image_.isNull() || viewport_rect_.isNull())
        return;

    const double scale_x = image_.width() / image_rect_.width();
    const double scale_y = image_.height() / image_rect_.height();

    const QRectF source_rect((viewport_rect_.left() - image_rect_.left()) * scale_x,
                             (viewport_rect_.top() - image_rect_.top()) * scale_y,
                             viewport_rect_.width() * scale_x, viewport_rect_.height() * scale_y);

    painter.drawImage(image_rect_, image_, source_rect);
}

void ZoomLabel::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.fillRect(rect(), Qt::black);
    drawViewport(painter);
}

void ZoomLabel::display() {
    update_image_rect();
    clamp_viewport();
    update_viewport_();
    update();
}

QPointF ZoomLabel::mouse_to_image(const QPointF &mouse_position) const {
    const QPointF viewport_position = mouse_to_viewport(mouse_position);

    const double scale_x = static_cast<double>(image_.width()) / image_rect_.width();
    const double scale_y = static_cast<double>(image_.height()) / image_rect_.height();

    return QPointF((viewport_position.x() - image_rect_.left()) * scale_x,
                   (viewport_position.y() - image_rect_.top()) * scale_y);
}

QPointF ZoomLabel::mouse_to_viewport(const QPointF &mouse_position) const {
    const double nx = (mouse_position.x() - image_rect_.left()) / image_rect_.width();
    const double ny = (mouse_position.y() - image_rect_.top()) / image_rect_.height();

    return QPointF(viewport_rect_.left() + nx * viewport_rect_.width(),
                   viewport_rect_.top() + ny * viewport_rect_.height());
}

void ZoomLabel::update_image_rect() {
    QSizeF scaledSize = image_.size();
    scaledSize.scale(size(), Qt::KeepAspectRatio);

    double x = 0.0;
    double y = 0.0;

    if (alignment_ & Qt::AlignRight) {
        x = width() - scaledSize.width();
    } else if (alignment_ & Qt::AlignHCenter) {
        x = (width() - scaledSize.width()) / 2.0;
    }

    if (alignment_ & Qt::AlignBottom) {
        y = height() - scaledSize.height();
    } else if (alignment_ & Qt::AlignVCenter) {
        y = (height() - scaledSize.height()) / 2.0;
    }

    image_rect_ = QRectF(x, y, scaledSize.width(), scaledSize.height());
}

void ZoomLabel::update_viewport_() {
    const QSizeF size = image_rect_.size() / zoom_;
    viewport_rect_ =
        QRectF(viewport_center_.x() - size.width() / 2.0,
               viewport_center_.y() - size.height() / 2.0, size.width(), size.height());
}

// EVENTS

void ZoomLabel::wheelEvent(QWheelEvent *event) {
    if (image_.isNull())
        return;

    if (event->modifiers() & keyboard_modifier_) {
        const QPointF mouse_position = event->position();
        const QPointF anchor = mouse_to_viewport(mouse_position);

        if (event->angleDelta().y() > 0)
            zoom_ *= zoom_step_;
        else if (event->angleDelta().y() < 0)
            zoom_ = std::max(1.0, zoom_ / zoom_step_);

        const QSizeF size = image_rect_.size() / zoom_;

        const double nx = (mouse_position.x() - image_rect_.left()) / image_rect_.width();
        const double ny = (mouse_position.y() - image_rect_.top()) / image_rect_.height();

        viewport_center_ = QPointF(anchor.x() + (0.5 - nx) * size.width(),
                                   anchor.y() + (0.5 - ny) * size.height());

        display();
    }

    event->accept();
}

void ZoomLabel::resizeEvent(QResizeEvent *event) {
    display();
    event->accept();
}

void ZoomLabel::mousePressEvent(QMouseEvent *event) {
    setFocus();
    if (event->button() == Qt::MiddleButton) {
        panning_ = true;
        last_mouse_position_ = event->position();
    } else if (event->button() == Qt::RightButton) {
        if (image_rect_.contains(event->position()))
            emit zoom_label_right_clicked(
                selected_sample_index_,
                mouse_to_image(event->position())); // TODO change 0 to selected index via btns
    }
    event->accept();
}

void ZoomLabel::mouseMoveEvent(QMouseEvent *event) {
    if (panning_) {
        QPointF current_position = event->position();
        QPointF delta = current_position - last_mouse_position_;

        const double scale = 1 / zoom_;
        viewport_center_.setX(viewport_center_.x() - delta.x() * scale);
        viewport_center_.setY(viewport_center_.y() - delta.y() * scale);
        last_mouse_position_ = current_position;

        display();
        event->accept();
    }
}

void ZoomLabel::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::MiddleButton) {
        panning_ = false;
        event->accept();
    }
}

void ZoomLabel::keyPressEvent(QKeyEvent *event) {
    setFocus();
    if (event->key() >= Qt::Key_1 && event->key() <= Qt::Key_9)
        selected_sample_index_ = event->key() - Qt::Key_0;

    QWidget::keyPressEvent(event);
}

void ZoomLabel::keyReleaseEvent(QKeyEvent *event) {
    if (event->key() >= Qt::Key_1 && event->key() <= Qt::Key_9)
        selected_sample_index_ = -1;

    QWidget::keyReleaseEvent(event);
}

// SETTER

void ZoomLabel::setImage(const QImage &image) {
    image_ = image;
}

void ZoomLabel::setAlignment(Qt::Alignment alignment) {
    alignment_ = alignment;
    QLabel::setAlignment(alignment_);
}

void ZoomLabel::setTransformationMode(Qt::TransformationMode mode) {
    transformation_mode_ = mode;
}

void ZoomLabel::setZoomPercent(double value) {
    if (value < 1) {
        zoom_ = 1;
    } else {
        zoom_ = value;
    }
    display();
}

void ZoomLabel::setZoomStepPercent(double value) {
    zoom_step_ = value;
}
