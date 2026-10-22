#include "quappo/gui/video_label.hpp"



VideoLabel::VideoLabel(QWidget* parent): 
    QLabel(parent)
{
    setAlignment(Qt::AlignCenter);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    QLabel::setStyleSheet("background-color: #282828;");
}

void VideoLabel::setImage(const QImage& image)
{
    image_ = image;
}

void VideoLabel::display()
{
    update();
}

void VideoLabel::paintEvent(QPaintEvent*)
{
    if (image_.isNull()){
        return;
    }
        
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, false);

    const QSize scaledSize =
        image_.size().scaled(size(), Qt::KeepAspectRatio);

    const QRect targetRect(
        (width() - scaledSize.width()) / 2,
        (height() - scaledSize.height()) / 2,
        scaledSize.width(),
        scaledSize.height()
    );

    painter.drawImage(targetRect, image_);
}