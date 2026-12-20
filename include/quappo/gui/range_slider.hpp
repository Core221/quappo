#pragma once
#include <QApplication>
#include <QMouseEvent>
#include <QPainter>
#include <QSlider>
#include <QStyleHints>
#include <QStyleOptionSlider>

#include <algorithm>
#include <cmath>
#include <iostream>

#include "quappo/gui/range_slider_style.hpp"

/*
value - This property holds the value of the first handle in the range from - to.
If from is greater than to, the value of the first handle must be greater than the second, and vice versa.
The default value is 0.0.

handle	- This property holds the first handle item.

visualPosition - This property holds the visual position of the first handle.
The position is expressed as a fraction of the control's size, in the range 0.0 - 1.0. When the control is mirrored, the value is equal to 1.0 - position. This makes the value suitable for visualizing the slider, taking right-to-left support into account.

position - This property holds the logical position of the first handle.
The position is expressed as a fraction of the control's size, in the range 0.0 - 1.0. For visualizing a slider, the right-to-left aware visualPosition should be used instead.

pressed - This property holds whether the first handle is pressed by either touch, mouse, or keys.

hovered - This property holds whether the first handle is hovered. This property was introduced in QtQuick.Controls 2.1.

implicitHandleWidth - This property holds the implicit width of the first handle. This property was introduced in QtQuick.Controls 2.5.

implicitHandleHeight - This property holds the implicit height of the first handle. This property was introduced in QtQuick.Controls 2.5.

*/
struct Handle {
    // handle = item;
    bool hovered = false;
    double implicit_handle_height = 0.0;
    double implicit_handle_width = 0.0;
    double position = 0.0;
    bool pressed = false;
    double value = 0.0;
    double visual_position = 0.0;
};

class RangeSlider : public QWidget {
    Q_OBJECT
    Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE set_orientation NOTIFY orientation_changed)
    Q_PROPERTY(bool vertical READ vertical)
    Q_PROPERTY(bool horizontal READ horizontal)
    Q_PROPERTY(double touch_drag_threshold READ touch_drag_threshold WRITE set_touch_drag_threshold NOTIFY touch_drag_threshold_changed)
    Q_PROPERTY(bool crossing_enabled READ crossing_enabled WRITE set_crossing_enabled NOTIFY crossing_enabled_changed)
    Q_PROPERTY(bool handles_crossed READ handles_crossed NOTIFY handles_crossed_changed)
    Q_PROPERTY(bool mirrored READ mirrored WRITE set_mirrored_enabled NOTIFY mirrored_changed)
    Q_PROPERTY(double from READ from WRITE set_from NOTIFY from_changed)
    Q_PROPERTY(double to READ to WRITE set_to NOTIFY to_changed)
    Q_PROPERTY(bool live READ live WRITE set_live NOTIFY live_changed)
    Q_PROPERTY(SnapMode snap_mode READ snap_mode WRITE set_snap_mode NOTIFY snap_mode_changed)
    Q_PROPERTY(double step_size READ step_size WRITE set_step_size NOTIFY step_size_changed)

    Q_PROPERTY(QColor trackColor READ track_color WRITE set_track_color)
    Q_PROPERTY(QColor remainderColor READ remainder_color WRITE set_remainder_color)
    Q_PROPERTY(QColor backgroundColorEnabled READ background_color_enabled WRITE set_background_color_enabled)
    Q_PROPERTY(QColor backgroundColorDisabled READ background_color_disabled WRITE set_background_color_disabled)

    Q_PROPERTY(QColor handleColor READ handle_color WRITE set_handle_color)
    Q_PROPERTY(QColor handleBorderColor READ handle_border_color WRITE set_handle_border_color)
    Q_PROPERTY(QColor handleHoverColor READ handle_hover_color WRITE set_handle_hover_color)
    Q_PROPERTY(QColor handleHoverBorderColor READ handle_hover_border_color WRITE set_handle_hover_border_color)
    Q_PROPERTY(QColor handlePressedColor READ handle_pressed_color WRITE set_handle_pressed_color)
    Q_PROPERTY(QColor handlePressedBorderColor READ handle_pressed_border_color WRITE set_handle_pressed_border_color)

    Q_PROPERTY(int trackHeight READ track_height WRITE set_track_height)
    Q_PROPERTY(int trackRadius READ track_radius WRITE set_track_radius)
    Q_PROPERTY(int handleSize READ handle_size WRITE set_handle_size)
    Q_PROPERTY(int handleRadius READ handle_radius WRITE set_handle_radius)

  protected:
    void paintEvent(QPaintEvent *event) override;
    void initRangeStyleOption(QStyleOptionRangeSlider *opt) const;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

  public:
    enum class SnapMode { NoSnap, SnapAlways, SnapOnRelease };
    Q_ENUM(SnapMode)

    explicit RangeSlider(QWidget *parent = nullptr);
    explicit RangeSlider(Qt::Orientation orientation, QWidget *parent = nullptr);

    bool crossing_enabled() const;
    void set_crossing_enabled(bool enabled);

    bool handles_crossed() const;

    double effective_first_value() const;
    double effective_second_value() const;

    bool mirrored() const;
    void set_mirrored_enabled(bool enable);

    double from() const;
    void set_from(double value);

    double to() const;
    void set_to(double value);

    bool horizontal() const;
    bool vertical() const;

    bool live() const;
    void set_live(bool value);

    Qt::Orientation orientation() const;
    void set_orientation(Qt::Orientation orientation);

    SnapMode snap_mode() const;
    void set_snap_mode(SnapMode mode);

    double step_size() const;
    void set_step_size(double value);

    double touch_drag_threshold() const;
    void set_touch_drag_threshold(double threshold);

    // methods
    void first_decrease();
    void first_increase();

    void second_decrease();
    void second_increase();

    void set_values(double first_value, double second_value);
    double value_at(double position) const;
    double position_at(double position) const;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

    QColor track_color() const;
    void set_track_color(const QColor &c);

    QColor remainder_color() const;
    void set_remainder_color(const QColor &c);

    QColor background_color_enabled() const;
    void set_background_color_enabled(const QColor &c);

    QColor background_color_disabled() const;
    void set_background_color_disabled(const QColor &c);

    QColor handle_color() const;
    void set_handle_color(const QColor &c);

    QColor handle_border_color() const;
    void set_handle_border_color(const QColor &c);

    QColor handle_hover_color() const;
    void set_handle_hover_color(const QColor &c);

    QColor handle_hover_border_color() const;
    void set_handle_hover_border_color(const QColor &c);

    QColor handle_pressed_color() const;
    void set_handle_pressed_color(const QColor &c);

    QColor handle_pressed_border_color() const;
    void set_handle_pressed_border_color(const QColor &c);

    int track_height() const;
    void set_track_height(int h);

    int track_radius() const;
    void set_track_radius(int r);

    int handle_size() const;
    void set_handle_size(int s);

    int handle_radius() const;
    void set_handle_radius(int r);

  private:
    Handle first_;
    Handle second_;
    Qt::Orientation orientation_;

    bool crossing_enabled_;
    bool handles_crossed_;
    bool mirrored_;

    double from_;
    double to_;

    bool live_;

    SnapMode snap_mode_;

    double step_size_;
    double touch_drag_threshold_;

    QColor track_color_;
    QColor remainder_color_;
    QColor background_color_enabled_;
    QColor background_color_disabled_;
    QColor handle_color_;
    QColor handle_border_color_;
    QColor handle_hover_color_;
    QColor handle_hover_border_color_;
    QColor handle_pressed_color_;
    QColor handle_pressed_border_color_;

    int track_height_;
    int track_radius_;
    int handle_size_;
    int handle_radius_;

    bool first_handle_active_; // remebers the last handle which was focused
    bool overlapping_press_;   // case for when handles are over each other

    void set_handles_crossed(bool crossed);

  signals:
    void first_moved();
    void second_moved();

    void crossing_enabled_changed(bool enabled);
    void handles_crossed_changed(bool crossed);
    void mirrored_changed(bool mirrored);

    void from_changed(double from);
    void to_changed(double to);
    void live_changed(bool live);

    void orientation_changed(Qt::Orientation orientation);
    void snap_mode_changed(SnapMode mode);
    void step_size_changed(double step_size);
    void touch_drag_threshold_changed(double threshold);
};
