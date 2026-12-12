#pragma once
#include <algorithm>

#include <QImage>
#include <QKeyEvent>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPointF>
#include <QRectF>
#include <QResizeEvent>
#include <QWheelEvent>


class ZoomLabel : public QLabel {
    Q_OBJECT
  public:
    explicit ZoomLabel(QWidget *parent = nullptr);
    void setImage(const QImage &image);
    void display();

    void setAlignment(Qt::Alignment alignment);
    void setTransformationMode(Qt::TransformationMode mode);
    void setZoomPercent(double zoom_percent);
    void setZoomStepPercent(double zoom_step_percent);

  protected:
    void wheelEvent(QWheelEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

  signals:
    void zoom_label_right_clicked(const int index, const QPointF &position);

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
    int selected_sample_index_;

    QPointF mouse_to_viewport(const QPointF &mouse_position) const;
    QPointF mouse_to_image(const QPointF &mouse_position) const;

    void update_image_rect();
    void update_viewport_();
    void clamp_viewport();
    void drawViewport(QPainter &painter);
};
