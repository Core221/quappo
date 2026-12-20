#include "quappo/gui/range_slider.hpp"

RangeSlider::RangeSlider(QWidget *parent) : RangeSlider(Qt::Horizontal, parent) {}

RangeSlider::RangeSlider(Qt::Orientation orientation, QWidget *parent)
    : QWidget(parent), orientation_(orientation), crossing_enabled_(false), handles_crossed_(false), mirrored_(false), from_(0.0), to_(1.0), live_(true), snap_mode_(SnapMode::NoSnap), step_size_(0.0), touch_drag_threshold_(QApplication::styleHints()->startDragDistance()), track_color_(), remainder_color_(), background_color_enabled_(), background_color_disabled_(), handle_color_(),
      handle_border_color_(), handle_hover_color_(), handle_hover_border_color_(), handle_pressed_color_(), handle_pressed_border_color_(), track_height_(-1), track_radius_(-1), handle_size_(-1), handle_radius_(-1), first_handle_active_(true), overlapping_press_(false) {
    set_values(0.0, 1.0);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
}

void RangeSlider::initRangeStyleOption(QStyleOptionRangeSlider *opt) const {
    opt->initFrom(this);
    opt->subControls = QStyleOptionRangeSlider::SC_All;
    opt->orientation = orientation_;
    opt->first_visual_position = first_.visual_position;
    opt->second_visual_position = second_.visual_position;
    opt->first_hovered = first_.hovered;
    opt->first_pressed = first_.pressed;
    opt->second_hovered = second_.hovered;
    opt->second_pressed = second_.pressed;

    opt->track_color = track_color_;
    opt->remainder_color = remainder_color_;
    opt->background_color_enabled = background_color_enabled_;
    opt->background_color_disabled = background_color_disabled_;
    opt->handle_color = handle_color_;
    opt->handle_border_color = handle_border_color_;
    opt->handle_hover_color = handle_hover_color_;
    opt->handle_hover_border_color = handle_hover_border_color_;
    opt->handle_pressed_color = handle_pressed_color_;
    opt->handle_pressed_border_color = handle_pressed_border_color_;
    opt->track_height = track_height_;
    opt->track_radius = track_radius_;
    opt->handle_size = handle_size_;
    opt->handle_radius = handle_radius_;
}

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

void RangeSlider::set_crossing_enabled(bool enabled) {
    if (crossing_enabled_ == enabled) {
        return;
    }

    double first_value = first_.value;
    double second_value = second_.value;

    if (!enabled && handles_crossed_) {
        std::swap(first_value, second_value);
    }

    crossing_enabled_ = enabled;

    set_values(first_value, second_value);

    emit crossing_enabled_changed(enabled);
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
        return first_.value;
    } else {
        return second_.value;
    }
}

/*
This property holds the value of the handle in the visual "second" position (rightmost in horizontal, topmost in vertical orientation).
When crossingEnabled is false or handles haven't crossed, this is equal to second.value. When handles have crossed, this represents the value of the handle in the visual "second" position (rightmost in horizontal, topmost in vertical orientation).
*/
double RangeSlider::effective_second_value() const {
    if (!handles_crossed_) {
        return second_.value;
    } else {
        return first_.value;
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
    if (mirrored_ == enable) {
        return;
    }

    mirrored_ = enable;
    set_values(first_.value, second_.value);
    emit mirrored_changed(enable);
}

/*
This property holds the starting value for the range. The default value is 0.0.

See also to, first.value, and second.value.
*/
double RangeSlider::from() const {
    return from_;
}

void RangeSlider::set_from(double value) {
    if (qFuzzyCompare(from_, value)) {
        return;
    }

    from_ = value;
    set_values(first_.value, second_.value);
    emit from_changed(value);
}

/*
This property holds the end value for the range. The default value is 1.0.

See also from, first.value, and second.value.
*/
double RangeSlider::to() const {
    return to_;
}

void RangeSlider::set_to(double value) {
    if (qFuzzyCompare(to_, value)) {
        return;
    }

    to_ = value;
    set_values(first_.value, second_.value);
    emit to_changed(value);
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
    if (live_ == value) {
        return;
    }

    live_ = value;
    emit live_changed(value);
}

Qt::Orientation RangeSlider::orientation() const {
    return orientation_;
}

void RangeSlider::set_orientation(Qt::Orientation orientation) {
    if (orientation_ == orientation) {
        return;
    }

    orientation_ = orientation;
    updateGeometry();
    update();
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
    if (value < 0.0 || qFuzzyCompare(step_size_, value)) {
        return;
    }

    step_size_ = value;
    emit step_size_changed(value);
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

// Methods

/*
Decreases the value of the handle by stepSize, or 0.1 if stepSize is not defined.
*/
void RangeSlider::first_decrease() {
    double step = step_size_ > 0.0 ? step_size_ : 0.1;
    set_values(first_.value - step, second_.value);
}

/*
Increases the value of the handle by stepSize, or 0.1 if stepSize is not defined.
*/
void RangeSlider::first_increase() {
    double step = step_size_ > 0.0 ? step_size_ : 0.1;
    set_values(first_.value + step, second_.value);
}

/*
Decreases the value of the handle by stepSize, or 0.1 if stepSize is not defined.
*/
void RangeSlider::second_decrease() {
    double step = step_size_ > 0.0 ? step_size_ : 0.1;
    set_values(first_.value, second_.value - step);
}

/*
Increases the value of the handle by stepSize, or 0.1 if stepSize is not defined.
*/
void RangeSlider::second_increase() {
    double step = step_size_ > 0.0 ? step_size_ : 0.1;
    set_values(first_.value, second_.value + step);
}

/*
Sets first.value and second.value with the given arguments.

If to is larger than from and firstValue is larger than secondValue, firstValue will be clamped to secondValue.

If from is larger than to and secondValue is larger than firstValue, secondValue will be clamped to firstValue.

This function may be necessary to set the first and second values after the control has been completed, as there is a circular dependency between firstValue and secondValue which can cause assigned values to be clamped to each other.
*/
void RangeSlider::set_values(double first_value, double second_value) {
    const double minimum = std::min(from_, to_);
    const double maximum = std::max(from_, to_);

    first_value = std::clamp(first_value, minimum, maximum);
    second_value = std::clamp(second_value, minimum, maximum);

    if (!crossing_enabled_) {
        const bool firstChanged = !qFuzzyCompare(first_value, first_.value);
        const bool secondChanged = !qFuzzyCompare(second_value, second_.value);

        if (from_ <= to_ && first_value > second_value) {
            if (firstChanged || !secondChanged) {
                first_value = second_value; // first_ wurde bewegt ODER beide gleichzeitig gesetzt -> first_ stoppt an second_
            } else {
                second_value = first_value; // nur second_ wurde bewegt -> second_ stoppt an first_
            }
        } else if (from_ > to_ && first_value < second_value) {
            if (firstChanged || !secondChanged) {
                first_value = second_value;
            } else {
                second_value = first_value;
            }
        }

        set_handles_crossed(false);
    } else {
        const bool crossed = (from_ <= to_) ? (first_value > second_value) : (first_value < second_value);
        set_handles_crossed(crossed);
    }

    first_.value = first_value;
    second_.value = second_value;

    first_.position = position_at(first_.value);
    second_.position = position_at(second_.value);

    first_.visual_position = mirrored_ ? 1.0 - first_.position : first_.position;
    second_.visual_position = mirrored_ ? 1.0 - second_.position : second_.position;

    update();
}

/*
Returns the value for the given position. (transformation from normed slider position to actual value)
*/
double RangeSlider::value_at(double position) const {
    position = std::clamp(position, 0.0, 1.0);

    return from_ + position * (to_ - from_);
}

double RangeSlider::position_at(double value) const {
    if (qFuzzyCompare(from_, to_)) {
        return 0.0;
    }

    return (value - from_) / (to_ - from_);
}

void RangeSlider::paintEvent(QPaintEvent *) {
    QPainter p(this);
    QStyleOptionRangeSlider opt;
    initRangeStyleOption(&opt);
    style()->drawComplexControl(RangeSliderStyle::CC_RangeSlider, &opt, &p, this);
}

QSize RangeSlider::sizeHint() const {
    ensurePolished();
    const int SliderLength = 84; // Originalwert aus Qt's qslider.cpp

    QStyleOptionSlider opt;
    opt.initFrom(this);
    opt.orientation = orientation_;

    int length = style()->pixelMetric(QStyle::PM_SliderLength, &opt, this);
    int thick = style()->pixelMetric(QStyle::PM_SliderThickness, &opt, this);

    int w = SliderLength;
    int h = std::max(thick, length);
    if (orientation_ == Qt::Vertical) {
        std::swap(w, h);
    }
    return style()->sizeFromContents(QStyle::CT_Slider, &opt, QSize(w, h), this);
}

QSize RangeSlider::minimumSizeHint() const {
    QSize s = sizeHint();
    QStyleOptionSlider opt;
    opt.initFrom(this);
    opt.orientation = orientation_;

    const int length = style()->pixelMetric(QStyle::PM_SliderLength, &opt, this);
    if (orientation_ == Qt::Horizontal) {
        s.setWidth(length * 2);
    } else {
        s.setHeight(length * 2);
    }
    return s;
}

// MOUSE EVENTS========================================================================

void RangeSlider::mousePressEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) {
        QWidget::mousePressEvent(event);
        return;
    }

    QStyleOptionRangeSlider opt;
    initRangeStyleOption(&opt);

    const QPoint pos = event->position().toPoint();
    const auto hit = style()->hitTestComplexControl(RangeSliderStyle::CC_RangeSlider, &opt, pos, this);

    first_.pressed = false;
    second_.pressed = false;
    overlapping_press_ = false;

    const bool overlapped = !crossing_enabled_ && qFuzzyIsNull(first_.value - second_.value);

    if (hit == QStyleOptionRangeSlider::SC_FirstHandle || hit == QStyleOptionRangeSlider::SC_SecondHandle) {
        if (overlapped) {
            // Beide Handles liegen aufeinander -> Richtung beim ersten Ziehen entscheiden
            overlapping_press_ = true;
        } else if (hit == QStyleOptionRangeSlider::SC_FirstHandle) {
            first_.pressed = true;
            first_handle_active_ = true;
        } else {
            second_.pressed = true;
            first_handle_active_ = false;
        }
        update();
    } else if (hit == QStyleOptionRangeSlider::SC_Groove) {
        const QRect groove = style()->subControlRect(RangeSliderStyle::CC_RangeSlider, &opt, QStyleOptionRangeSlider::SC_Groove, this);
        const QRect handle = style()->subControlRect(RangeSliderStyle::CC_RangeSlider, &opt, QStyleOptionRangeSlider::SC_FirstHandle, this);

        double visualPos = 0.0;
        if (orientation_ == Qt::Horizontal) {
            const int pad = handle.width() / 2;
            const int travel = groove.width() - handle.width();
            if (travel > 0) {
                visualPos = static_cast<double>(pos.x() - (groove.left() + pad)) / travel;
            }
        } else {
            const int pad = handle.height() / 2;
            const int travel = groove.height() - handle.height();
            if (travel > 0) {
                visualPos = static_cast<double>((groove.bottom() - pad) - pos.y()) / travel;
            }
        }
        visualPos = std::clamp(visualPos, 0.0, 1.0);

        const double logicalPos = mirrored_ ? (1.0 - visualPos) : visualPos;
        double clickedVal = value_at(logicalPos);

        if (snap_mode_ != SnapMode::NoSnap && step_size_ > 0.0) {
            clickedVal = from_ + std::round((clickedVal - from_) / step_size_) * step_size_;
        }

        // Logisches Handle wählen (inkl. Sonderfall: beide Handles liegen übereinander)
        bool moveFirst = false;
        if (overlapped) {
            moveFirst = (from_ <= to_) ? (clickedVal < first_.value) : (clickedVal > first_.value);
        } else {
            moveFirst = (std::abs(clickedVal - first_.value) <= std::abs(clickedVal - second_.value));
        }

        if (moveFirst) {
            first_.pressed = true;
            first_handle_active_ = true;
            set_values(clickedVal, second_.value);
            emit first_moved();
        } else {
            second_.pressed = true;
            first_handle_active_ = false;
            set_values(first_.value, clickedVal);
            emit second_moved();
        }
    }
}

void RangeSlider::mouseMoveEvent(QMouseEvent *event) {
    QStyleOptionRangeSlider opt;
    initRangeStyleOption(&opt);
    const QPoint pos = event->position().toPoint();

    if (!first_.pressed && !second_.pressed && !overlapping_press_) {
        const auto hit = style()->hitTestComplexControl(RangeSliderStyle::CC_RangeSlider, &opt, pos, this);
        const bool h1 = (hit == QStyleOptionRangeSlider::SC_FirstHandle);
        const bool h2 = (hit == QStyleOptionRangeSlider::SC_SecondHandle);

        if (first_.hovered != h1 || second_.hovered != h2) {
            first_.hovered = h1;
            second_.hovered = h2;
            update();
        }
        return;
    }

    const QRect groove = style()->subControlRect(RangeSliderStyle::CC_RangeSlider, &opt, QStyleOptionRangeSlider::SC_Groove, this);
    const QRect handle = style()->subControlRect(RangeSliderStyle::CC_RangeSlider, &opt, QStyleOptionRangeSlider::SC_FirstHandle, this);

    double visualPos = 0.0;
    if (orientation_ == Qt::Horizontal) {
        const int pad = handle.width() / 2;
        const int travel = groove.width() - handle.width();
        if (travel > 0) {
            visualPos = static_cast<double>(pos.x() - (groove.left() + pad)) / travel;
        }
    } else {
        const int pad = handle.height() / 2;
        const int travel = groove.height() - handle.height();
        if (travel > 0) {
            visualPos = static_cast<double>((groove.bottom() - pad) - pos.y()) / travel;
        }
    }
    visualPos = std::clamp(visualPos, 0.0, 1.0);

    const double logicalPos = mirrored_ ? (1.0 - visualPos) : visualPos;
    double newVal = value_at(logicalPos);

    if (snap_mode_ == SnapMode::SnapAlways && step_size_ > 0.0) {
        newVal = from_ + std::round((newVal - from_) / step_size_) * step_size_;
    }

    // Bei übereinanderliegenden Handles jetzt anhand der Bewegungsrichtung entscheiden
    if (overlapping_press_) {
        if (qFuzzyCompare(newVal, first_.value)) {
            return; // Maus hat sich noch keinen Schritt bewegt
        }
        const bool dragTowardFirst = (from_ <= to_) ? (newVal < first_.value) : (newVal > first_.value);
        if (dragTowardFirst) {
            first_.pressed = true;
            first_handle_active_ = true;
        } else {
            second_.pressed = true;
            first_handle_active_ = false;
        }
        overlapping_press_ = false;
    }

    if (first_.pressed) {
        set_values(newVal, second_.value);
        if (live_) {
            emit first_moved();
        }
    } else if (second_.pressed) {
        set_values(first_.value, newVal);
        if (live_) {
            emit second_moved();
        }
    }
}

void RangeSlider::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() != Qt::LeftButton) {
        QWidget::mouseReleaseEvent(event);
        return;
    }

    if (first_.pressed || second_.pressed || overlapping_press_) {
        if (snap_mode_ == SnapMode::SnapOnRelease && step_size_ > 0.0) {
            if (first_.pressed) {
                const double snapped = from_ + std::round((first_.value - from_) / step_size_) * step_size_;
                set_values(snapped, second_.value);
            } else {
                const double snapped = from_ + std::round((second_.value - from_) / step_size_) * step_size_;
                set_values(first_.value, snapped);
            }
        }

        if (!live_) {
            if (first_.pressed) {
                emit first_moved();
            }
            if (second_.pressed) {
                emit second_moved();
            }
        }

        first_.pressed = false;
        second_.pressed = false;
        overlapping_press_ = false;
        update();
    }
}

void RangeSlider::leaveEvent(QEvent *event) {
    if (first_.hovered || second_.hovered) {
        first_.hovered = false;
        second_.hovered = false;
        update();
    }
    QWidget::leaveEvent(event);
}

void RangeSlider::keyPressEvent(QKeyEvent *event) {
    auto increase = [&]() {
        if (!crossing_enabled_ && qFuzzyIsNull(first_.value - second_.value)) {
            first_handle_active_ = (from_ > to_);
        }
        if (first_handle_active_) {
            first_increase();
            emit first_moved();
        } else {
            second_increase();
            emit second_moved();
        }
    };

    auto decrease = [&]() {
        if (!crossing_enabled_ && qFuzzyIsNull(first_.value - second_.value)) {
            first_handle_active_ = (from_ <= to_);
        }
        if (first_handle_active_) {
            first_decrease();
            emit first_moved();
        } else {
            second_decrease();
            emit second_moved();
        }
    };

    switch (event->key()) {
    case Qt::Key_Right:
    case Qt::Key_Up:
        mirrored_ ? decrease() : increase();
        event->accept();
        break;

    case Qt::Key_Left:
    case Qt::Key_Down:
        mirrored_ ? increase() : decrease();
        event->accept();
        break;

    case Qt::Key_Home:
        if (first_handle_active_) {
            set_values(from_, second_.value);
            emit first_moved();
        } else {
            set_values(first_.value, from_);
            emit second_moved();
        }
        event->accept();
        break;

    case Qt::Key_End:
        if (first_handle_active_) {
            set_values(to_, second_.value);
            emit first_moved();
        } else {
            set_values(first_.value, to_);
            emit second_moved();
        }
        event->accept();
        break;

    default:
        QWidget::keyPressEvent(event);
        break;
    }
}

void RangeSlider::wheelEvent(QWheelEvent *event) {
    const int delta = event->angleDelta().y();
    if (delta == 0) {
        QWidget::wheelEvent(event);
        return;
    }

    // Wenn die Maus direkt über einem Handle schwebt, dieses wählen – sonst das zuletzt aktive
    const bool stepUp = mirrored_ ? (delta < 0) : (delta > 0);
    const bool overlapped = !crossing_enabled_ && qFuzzyIsNull(first_.value - second_.value);

    bool targetFirst = first_handle_active_;
    if (overlapped) {
        // Liegen beide Handles aufeinander, bestimmt die Scroll-Richtung das bewegliche Handle
        targetFirst = (from_ <= to_) ? !stepUp : stepUp;
        first_handle_active_ = targetFirst;
    } else if (first_.hovered) {
        targetFirst = true;
        first_handle_active_ = true;
    } else if (second_.hovered) {
        targetFirst = false;
        first_handle_active_ = false;
    }

    if (targetFirst) {
        stepUp ? first_increase() : first_decrease();
        emit first_moved();
    } else {
        stepUp ? second_increase() : second_decrease();
        emit second_moved();
    }

    event->accept();
}

// COLOR==============================================================================================================

QColor RangeSlider::track_color() const {
    return track_color_;
}

void RangeSlider::set_track_color(const QColor &c) {
    track_color_ = c;
    update();
}

QColor RangeSlider::remainder_color() const {
    return remainder_color_;
}

void RangeSlider::set_remainder_color(const QColor &c) {
    remainder_color_ = c;
    update();
}

QColor RangeSlider::background_color_enabled() const {
    return background_color_enabled_;
}

void RangeSlider::set_background_color_enabled(const QColor &c) {
    background_color_enabled_ = c;
    update();
}

QColor RangeSlider::background_color_disabled() const {
    return background_color_disabled_;
}

void RangeSlider::set_background_color_disabled(const QColor &c) {
    background_color_disabled_ = c;
    update();
}

QColor RangeSlider::handle_color() const {
    return handle_color_;
}

void RangeSlider::set_handle_color(const QColor &c) {
    handle_color_ = c;
    update();
}

QColor RangeSlider::handle_border_color() const {
    return handle_border_color_;
}

void RangeSlider::set_handle_border_color(const QColor &c) {
    handle_border_color_ = c;
    update();
}

QColor RangeSlider::handle_hover_color() const {
    return handle_hover_color_;
}

void RangeSlider::set_handle_hover_color(const QColor &c) {
    handle_hover_color_ = c;
    update();
}

QColor RangeSlider::handle_hover_border_color() const {
    return handle_hover_border_color_;
}

void RangeSlider::set_handle_hover_border_color(const QColor &c) {
    handle_hover_border_color_ = c;
    update();
}

QColor RangeSlider::handle_pressed_color() const {
    return handle_pressed_color_;
}

void RangeSlider::set_handle_pressed_color(const QColor &c) {
    handle_pressed_color_ = c;
    update();
}

QColor RangeSlider::handle_pressed_border_color() const {
    return handle_pressed_border_color_;
}

void RangeSlider::set_handle_pressed_border_color(const QColor &c) {
    handle_pressed_border_color_ = c;
    update();
}

int RangeSlider::track_height() const {
    return track_height_;
}

void RangeSlider::set_track_height(int h) {
    track_height_ = h;
    updateGeometry();
    update();
}

int RangeSlider::track_radius() const {
    return track_radius_;
}

void RangeSlider::set_track_radius(int r) {
    track_radius_ = r;
    update();
}

int RangeSlider::handle_size() const {
    return handle_size_;
}

void RangeSlider::set_handle_size(int s) {
    handle_size_ = s;
    updateGeometry();
    update();
}

int RangeSlider::handle_radius() const {
    return handle_radius_;
}

void RangeSlider::set_handle_radius(int r) {
    handle_radius_ = r;
    update();
}
