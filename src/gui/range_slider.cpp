
#include "quappo/gui/range_slider.hpp"

RangeSlider::RangeSlider(QWidget *parent) : QSlider(parent), crossing_enabled_(false), handles_crossed_(false), mirrored_(false), from_(0.0), to_(1.0), live_(true), snap_mode_(SnapMode::NoSnap), step_size_(0.0), touch_drag_threshold_(QApplication::styleHints()->startDragDistance()) {}

RangeSlider::RangeSlider(Qt::Orientation orientation, QWidget *parent) : QSlider(orientation, parent), crossing_enabled_(false), handles_crossed_(false), mirrored_(false), from_(0.0), to_(1.0), live_(true), snap_mode_(SnapMode::NoSnap), step_size_(0.0), touch_drag_threshold_(QApplication::styleHints()->startDragDistance()) {}

/*
This property determines whether the slider handles can cross each other.
When false (the default), the first handle cannot be moved past the second handle, and vice versa. The values are constrained such that first.value <= second.value for normal ranges, or first.value >= second.value for inverted ranges.
Use the handlesCrossed property to detect when handles have swapped.
The default value is false.
When crossing is disabled, if handles were crossed then handles values will be exchanged.
This property was introduced in QtQuick.Controls 6.12.

See also handlesCrossed, first.value, and second.value.*/
bool RangeSlider::crossing_enabled() const {
    return crossing_enabled_;
}

void RangeSlider::set_crossing_enabled(bool value) {
    if (crossing_enabled_ == value) {
        return;
    }

    crossing_enabled_ = value;

    // TODO check functionality
    if (!crossing_enabled_ && handles_crossed()) {
        std::swap(first_.value, second_.value);
    }
}

bool RangeSlider::handles_crossed() const {
    return handles_crossed_;
}

// private helper function
void RangeSlider::set_handles_crossed(bool crossed) {
    if (handles_crossed_ == crossed) {
        return;
    }

    handles_crossed_ = crossed;
    emit handles_crossed_changed(crossed);
}

/*
This property holds the value of the handle that was originally created as the "first" handle, regardless of whether handles have crossed.
When crossingEnabled is false or handles haven't crossed, this is equal to first.value. When handles have crossed, this represents the value of the handle in the visual "first" position (leftmost in horizontal, bottommost in vertical orientation).
*/
double RangeSlider::effective_first_value() const {
    if (!handles_crossed_) {
        first_.value;
    } else {
        second_.value;
    }
}

/*
This property holds the value of the handle in the visual "second" position (rightmost in horizontal, topmost in vertical orientation).
When crossingEnabled is false or handles haven't crossed, this is equal to second.value. When handles have crossed, this represents the value of the handle in the visual "second" position (rightmost in horizontal, topmost in vertical orientation).
*/
double RangeSlider::effective_second_value() const {
    if (!handles_crossed_) {
        second_.value;
    } else {
        first_.value;
    }
}

/*
This property holds whether the control is mirrored.
This property is provided for convenience. A control is considered mirrored when its visual layout direction is right-to-left; that is, when LayoutMirroring.enabled is true.
As of Qt 6.2, the locale property no longer affects this property.
See also LayoutMirroring and Right-to-left User Interfaces.
*/
bool RangeSlider::mirrored() const {
    return mirrored_;
}
void RangeSlider::set_mirrored_enabled(bool enable) {
    mirrored_ = enable;
    // TODO send signal and handle visualisation swap
}

/*
This property holds the starting value for the range. The default value is 0.0.

See also to, first.value, and second.value.
*/
double RangeSlider::from() const {
    return from_;
}

void RangeSlider::set_from(double value) {
    from_ = value;
}

/*
This property holds the end value for the range. The default value is 1.0.

See also from, first.value, and second.value.
*/
double RangeSlider::to() const {
    return to_;
}

void RangeSlider::set_to(double value) {
    to_ = value;
}

bool RangeSlider::horizontal() const {
    return orientation() == Qt::Horizontal;
}

bool RangeSlider::vertical() const {
    return orientation() == Qt::Vertical;
}

/*
This property holds whether the slider provides live updates for the first.value and second.value properties while the respective handles are dragged.
The default value is true.
This property was introduced in QtQuick.Controls 2.2 (Qt 5.9).
*/
bool RangeSlider::live() const {
    return live_;
}

void RangeSlider::set_live(bool value) {
    live_ = value;
    // TODO Change the update behavior
}

Qt::Orientation RangeSlider::orientation() const {
    return QSlider::orientation();
}

void RangeSlider::set_orientation(Qt::Orientation orientation) {
    if (QSlider::orientation() == orientation) {
        return;
    }

    QSlider::setOrientation(orientation);
    emit orientation_changed(orientation);
}

/*
This property holds the snap mode.

The snap mode determines how the slider handles behave with regards to the stepSize.

Possible values:

Constant	                    Description
RangeSlider.NoSnap	            The slider does not snap (default).
RangeSlider.SnapAlways	        The slider snaps while the handle is dragged.
RangeSlider.SnapOnRelease	    The slider does not snap while being dragged, but only after the handle is released.

For visual explanations of the various modes, see the snapMode documentation of Slider.
*/

RangeSlider::SnapMode RangeSlider::snap_mode() const {
    return snap_mode_;
}

void RangeSlider::set_snap_mode(SnapMode mode) {
    if (snap_mode_ == mode) {
        return;
    }
    // TODO change something if enabled
    snap_mode_ = mode;
    emit snap_mode_changed(snap_mode_);
}

/*
This property holds the step size. The default value is 0.0.
See also snapMode, first.increase(), and first.decrease().
*/
double RangeSlider::step_size() const {
    return step_size_;
}

void RangeSlider::set_step_size(double value) {
    // TODOcheck for valid values
    step_size_ = value;
}

double RangeSlider::touch_drag_threshold() const {
    return touch_drag_threshold_;
}

void RangeSlider::set_touch_drag_threshold(double threshold) {
    if (threshold < 0.0 || qFuzzyCompare(touch_drag_threshold_, threshold)) {
        return;
    }

    touch_drag_threshold_ = threshold;
    emit touch_drag_threshold_changed(threshold);
}