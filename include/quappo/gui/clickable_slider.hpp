#pragma once

#include <QMouseEvent>
#include <QSlider>
#include <QStyle>
#include <QStyleOptionSlider>
#include <iostream>


class ClickableSlider : public QSlider {
    Q_OBJECT

  public:
    using QSlider::QSlider;

  protected:
    void mousePressEvent(QMouseEvent *event) override;
};