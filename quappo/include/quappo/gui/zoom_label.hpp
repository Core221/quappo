#pragma once
#include <algorithm>

#include <QLabel>
#include <QImage>
#include <QPointF>
#include <QRectF>
#include <QResizeEvent>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPainter>

class ZoomLabel : public QLabel
{
    Q_OBJECT
public:
    explicit ZoomLabel(QWidget *parent = nullptr);
    void setImage(const QImage& image);
    void display();

    void setAlignment(Qt::Alignment alignment);
    void setTransformationMode(Qt::TransformationMode mode);
    void setZoomPercent(double zoom_percent);
    void setZoomStepPercent(double zoom_step_percent);

protected:
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent* event) override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void zoom_label_right_clicked(const QPointF& position);

private:
    Qt::KeyboardModifiers keyboard_modifier_;
    Qt::Alignment alignment_;
    Qt::TransformationMode transformation_mode_;

    QImage image_;
    QRectF image_rect_;
    QPointF last_mouse_position_;
    QPointF viewport_center_;
    QRectF viewport_rect_;

    bool panning_;
    double zoom_;
    double zoom_step_;


    QPointF mouse_to_viewport(const QPointF& mouse_position) const;
    QPointF mouse_to_image(const QPointF& mouse_position) const;

    void update_image_rect();
    void update_viewport_();
    void clamp_viewport();
    void drawViewport(QPainter& painter);

};
