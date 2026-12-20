#pragma once

#include <algorithm>

#include <QColor>
#include <QPainter>
#include <QProxyStyle>
#include <QStyleOptionComplex>

class QStyleOptionRangeSlider : public QStyleOptionComplex {
  public:
    enum StyleOptionType { Type = SO_Complex };
    enum StyleOptionVersion { Version = 1 };

    static constexpr QStyle::SubControl SC_None = QStyle::SC_None;
    static constexpr QStyle::SubControl SC_Groove = static_cast<QStyle::SubControl>(0x00000001);
    static constexpr QStyle::SubControl SC_Span = static_cast<QStyle::SubControl>(0x00000002);
    static constexpr QStyle::SubControl SC_FirstHandle = static_cast<QStyle::SubControl>(0x00000004);
    static constexpr QStyle::SubControl SC_SecondHandle = static_cast<QStyle::SubControl>(0x00000008);
    static constexpr QStyle::SubControl SC_All = QStyle::SC_All;

    Qt::Orientation orientation = Qt::Horizontal;
    double first_visual_position = 0.0;
    double second_visual_position = 1.0;

    bool first_hovered = false;
    bool first_pressed = false;
    bool second_hovered = false;
    bool second_pressed = false;

    // QSS-Styling-Optionen (ungültig / < 0 -> Fallback auf QPalette / QStyle)
    QColor track_color;
    QColor remainder_color;
    QColor background_color_enabled;
    QColor background_color_disabled;

    QColor handle_color;
    QColor handle_border_color;
    QColor handle_hover_color;
    QColor handle_hover_border_color;
    QColor handle_pressed_color;
    QColor handle_pressed_border_color;

    int track_height = -1;
    int track_radius = -1;
    int handle_size = -1;
    int handle_radius = -1;
    int handle_border_width = -1;

    QStyleOptionRangeSlider() : QStyleOptionComplex(Version, Type) {}
};

class RangeSliderStyle : public QProxyStyle {
    Q_OBJECT
  public:
    static constexpr ComplexControl CC_RangeSlider = static_cast<ComplexControl>(CC_CustomBase + 1);

    explicit RangeSliderStyle(QStyle *baseStyle = nullptr) : QProxyStyle(baseStyle) {}

    void drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget = nullptr) const override;

    QRect subControlRect(ComplexControl control, const QStyleOptionComplex *option, SubControl subControl, const QWidget *widget = nullptr) const override;

    SubControl hitTestComplexControl(ComplexControl control, const QStyleOptionComplex *option, const QPoint &pos, const QWidget *widget = nullptr) const override;
};
