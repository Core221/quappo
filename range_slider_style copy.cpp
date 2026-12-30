#include "quappo/gui/range_slider_style.hpp"

QRect RangeSliderStyle::subControlRect(ComplexControl control, const QStyleOptionComplex *option, SubControl subControl, const QWidget *widget) const {
    if (control != CC_RangeSlider) {
        return QProxyStyle::subControlRect(control, option, subControl, widget);
    }

    const auto *opt = static_cast<const QStyleOptionRangeSlider *>(option);

    if (!opt) {
        return QRect();
    }

    const int innerSize = (opt->handle_size > 0) ? opt->handle_size : pixelMetric(PM_SliderLength, option, widget);
    const int borderW = (opt->handle_border_width >= 0) ? opt->handle_border_width : pixelMetric(PM_DefaultFrameWidth, option, widget);
    const int totalHandleSize = innerSize + borderW;

    const int thickness = (opt->track_height > 0) ? opt->track_height : std::max(4, pixelMetric(PM_SliderThickness, option, widget) / 4);
    const int pad = totalHandleSize / 2;

    QRect groove;
    if (opt->orientation == Qt::Horizontal) {
        groove = QRect(opt->rect.left(), opt->rect.center().y() - thickness / 2, opt->rect.width(), thickness);
    } else {
        groove = QRect(opt->rect.center().x() - thickness / 2, opt->rect.top(), thickness, opt->rect.height());
    }

    if (subControl == QStyleOptionRangeSlider::SC_Groove) {
        return groove;
    }

    auto handleRectAt = [&](double pos) {
        pos = std::clamp(pos, 0.0, 1.0);
        if (opt->orientation == Qt::Horizontal) {
            const int travel = std::max(0, groove.width() - totalHandleSize);
            const int cx = groove.left() + pad + qRound(pos * travel);
            return QRect(cx - pad, groove.center().y() - pad, totalHandleSize, totalHandleSize);
        } else {
            const int travel = std::max(0, groove.height() - totalHandleSize);
            const int cy = groove.bottom() - pad - qRound(pos * travel);
            return QRect(groove.center().x() - pad, cy - pad, totalHandleSize, totalHandleSize);
        }
    };

    const QRect r1 = handleRectAt(opt->first_visual_position);
    const QRect r2 = handleRectAt(opt->second_visual_position);

    if (subControl == QStyleOptionRangeSlider::SC_FirstHandle) {
        return r1;
    }
    if (subControl == QStyleOptionRangeSlider::SC_SecondHandle) {
        return r2;
    }

    if (subControl == QStyleOptionRangeSlider::SC_Span) {
        if (opt->orientation == Qt::Horizontal) {
            const int left = std::min(r1.center().x(), r2.center().x());
            const int right = std::max(r1.center().x(), r2.center().x());
            return QRect(left, groove.top(), right - left, groove.height());
        } else {
            const int top = std::min(r1.center().y(), r2.center().y());
            const int bottom = std::max(r1.center().y(), r2.center().y());
            return QRect(groove.left(), top, groove.width(), bottom - top);
        }
    }

    return QRect();
}

void RangeSliderStyle::drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget) const {
    if (control != CC_RangeSlider) {
        QProxyStyle::drawComplexControl(control, option, painter, widget);
        return;
    }

    const auto *opt = static_cast<const QStyleOptionRangeSlider *>(option);

    if (!opt) {
        return;
    }

    const bool enabled = (opt->state & State_Enabled);
    const QColor trackCol = opt->remainder_color.isValid() ? opt->remainder_color : (opt->track_color.isValid() ? opt->track_color : opt->palette.color(QPalette::Mid));
    const QColor spanCol = enabled ? (opt->background_color_enabled.isValid() ? opt->background_color_enabled : opt->palette.color(QPalette::Highlight)) : (opt->background_color_disabled.isValid() ? opt->background_color_disabled : opt->palette.color(QPalette::Disabled, QPalette::Highlight));
    const QRect groove = subControlRect(CC_RangeSlider, opt, QStyleOptionRangeSlider::SC_Groove, widget);
    const double trackRadius = (opt->track_radius >= 0) ? static_cast<double>(opt->track_radius) : std::min(groove.width(), groove.height()) / 2.0;

    painter->save();
    painter->setRenderHint(QPainter::Antialiasing, true);

    // 1. Inaktiver Track (Groove / Remainder)
    if (opt->subControls & QStyleOptionRangeSlider::SC_Groove) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(trackCol);
        painter->drawRoundedRect(groove, trackRadius, trackRadius);
    }

    // 2. Aktiver Span zwischen den beiden Handles
    if (opt->subControls & QStyleOptionRangeSlider::SC_Span) {
        const QRect span = subControlRect(CC_RangeSlider, opt, QStyleOptionRangeSlider::SC_Span, widget);
        painter->setPen(Qt::NoPen);
        painter->setBrush(spanCol);
        painter->drawRoundedRect(span, trackRadius, trackRadius);
    }

    // 3. Handles zeichnen (2px Border wie QSlider::handle:horizontal)
    const double handleRadius = (opt->handle_radius >= 0) ? static_cast<double>(opt->handle_radius) : 8.0;

    auto drawHandle = [&](const QRect &r, bool hovered, bool pressed) {
        QColor fill = opt->handle_color.isValid() ? opt->handle_color : opt->palette.color(QPalette::Highlight);
        QColor border = opt->handle_border_color.isValid() ? opt->handle_border_color : opt->palette.color(QPalette::Base);

        if (!enabled) {
            fill = opt->background_color_disabled.isValid() ? opt->background_color_disabled : opt->palette.color(QPalette::Disabled, QPalette::Button);
        } else if (pressed) {
            if (opt->handle_pressed_color.isValid())
                fill = opt->handle_pressed_color;
            if (opt->handle_pressed_border_color.isValid())
                border = opt->handle_pressed_border_color;
        } else if (hovered) {
            if (opt->handle_hover_color.isValid())
                fill = opt->handle_hover_color;
            if (opt->handle_hover_border_color.isValid())
                border = opt->handle_hover_border_color;
        }

        const double borderW = (opt->handle_border_width >= 0) ? static_cast<double>(opt->handle_border_width) : static_cast<double>(pixelMetric(PM_DefaultFrameWidth, option, widget));
        const double handleRadius = (opt->handle_radius >= 0) ? static_cast<double>(opt->handle_radius) : (r.width() / 2.0);
        const double inset = borderW / 2.0;

        const QRectF body = QRectF(r).adjusted(inset, inset, -inset, -inset);
        painter->setPen(borderW > 0.0 ? QPen(border, borderW) : QPen(Qt::NoPen));
        painter->setBrush(fill);
        painter->drawRoundedRect(body, handleRadius, handleRadius);
    };

    const QRect r1 = subControlRect(CC_RangeSlider, opt, QStyleOptionRangeSlider::SC_FirstHandle, widget);
    const QRect r2 = subControlRect(CC_RangeSlider, opt, QStyleOptionRangeSlider::SC_SecondHandle, widget);

    if (opt->first_pressed) {
        if (opt->subControls & QStyleOptionRangeSlider::SC_SecondHandle) {
            drawHandle(r2, opt->second_hovered, opt->second_pressed);
        }
        if (opt->subControls & QStyleOptionRangeSlider::SC_FirstHandle) {
            drawHandle(r1, opt->first_hovered, opt->first_pressed);
        }
    } else {
        if (opt->subControls & QStyleOptionRangeSlider::SC_FirstHandle) {
            drawHandle(r1, opt->first_hovered, opt->first_pressed);
        }
        if (opt->subControls & QStyleOptionRangeSlider::SC_SecondHandle) {
            drawHandle(r2, opt->second_hovered, opt->second_pressed);
        }
    }

    painter->restore();
}

QStyle::SubControl RangeSliderStyle::hitTestComplexControl(ComplexControl control, const QStyleOptionComplex *option, const QPoint &pos, const QWidget *widget) const {
    if (control != CC_RangeSlider) {
        return QProxyStyle::hitTestComplexControl(control, option, pos, widget);
    }

    const QRect r1 = subControlRect(CC_RangeSlider, option, QStyleOptionRangeSlider::SC_FirstHandle, widget);
    const QRect r2 = subControlRect(CC_RangeSlider, option, QStyleOptionRangeSlider::SC_SecondHandle, widget);

    if (r1.adjusted(-2, -2, 2, 2).contains(pos)) {
        return QStyleOptionRangeSlider::SC_FirstHandle;
    }
    if (r2.adjusted(-2, -2, 2, 2).contains(pos)) {
        return QStyleOptionRangeSlider::SC_SecondHandle;
    }

    const QRect groove = subControlRect(CC_RangeSlider, option, QStyleOptionRangeSlider::SC_Groove, widget);
    if (groove.adjusted(-4, -4, 4, 4).contains(pos)) {
        return QStyleOptionRangeSlider::SC_Groove;
    }

    return QStyleOptionRangeSlider::SC_None;
}
