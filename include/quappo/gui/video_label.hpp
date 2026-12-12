#pragma once

#include <QImage>
#include <QLabel>
#include <QPaintEvent>
#include <QPainter>


class QPaintEvent;

class VideoLabel final : public QLabel {
    Q_OBJECT

  public:
    explicit VideoLabel(QWidget *parent = nullptr);

    void setImage(const QImage &image);
    void display();

  protected:
    void paintEvent(QPaintEvent *event) override;

  private:
    QImage image_;
};