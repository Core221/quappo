#include "quappo/gui/clickable_slider.hpp"


void ClickableSlider::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QStyleOptionSlider opt;
        initStyleOption(&opt);

        const QRect handle = style()->subControlRect(QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, this);

        if (!handle.contains(event->position().toPoint())) {
            const int new_value = QStyle::sliderValueFromPosition(
                minimum(),
                maximum(),
                static_cast<int>(event->position().x()) - handle.width() / 2,
                width() - handle.width()
            );

            setValue(new_value);
            emit sliderReleased();
            event->accept();
            return;
        }
    }

    QSlider::mousePressEvent(event);
}