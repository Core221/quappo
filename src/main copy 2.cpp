#include <QApplication>
#include <QHoverEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QProxyStyle>
#include <QRegion>
#include <QSlider>
#include <QStyle>
#include <QStyleOptionSlider>
#include <QVBoxLayout>
#include <QWidget>
#include <algorithm>

#include "quappo/main.hpp"

Main::Main(QObject *parent) : QObject(parent) {}
Main::~Main() = default;

class HandleOnlySliderStyle : public QProxyStyle {
  public:
    explicit HandleOnlySliderStyle(QStyle *base = nullptr) : QProxyStyle(base) {}

    void drawComplexControl(ComplexControl control, const QStyleOptionComplex *option, QPainter *painter, const QWidget *widget = nullptr) const override {
        if (control == CC_Slider) {
            if (const auto *sliderOpt = qstyleoption_cast<const QStyleOptionSlider *>(option)) {
                QStyleOptionSlider handleOnly = *sliderOpt;
                handleOnly.subControls &= ~SC_SliderGroove;
                baseStyle()->drawComplexControl(control, &handleOnly, painter, widget);
                return;
            }
        }
        QProxyStyle::drawComplexControl(control, option, painter, widget);
    }
};

class NativeHandleRangeTest : public QWidget {
  public:
    NativeHandleRangeTest() {
        setMinimumHeight(40);
        setMouseTracking(true);

        handle_style_ = new HandleOnlySliderStyle(QApplication::style());
        handle_style_->setParent(this);

        slider1_ = new QSlider(Qt::Horizontal, this);
        slider2_ = new QSlider(Qt::Horizontal, this);

        for (QSlider *s : {slider1_, slider2_}) {
            s->setStyle(handle_style_);
            s->setRange(0, 10000);
            s->setFocusPolicy(Qt::NoFocus);
            s->setAttribute(Qt::WA_TransparentForMouseEvents, true);
        }

        slider1_->setSliderPosition(2500);
        slider2_->setSliderPosition(7500);
    }

  protected:
    void resizeEvent(QResizeEvent *e) override {
        QWidget::resizeEvent(e);
        slider1_->setGeometry(rect());
        slider2_->setGeometry(rect());
        updateHandleMasks();
    }

    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton) {
            return;
        }
        const QPoint pos = e->position().toPoint();
        if (handleRectFor(slider1_).adjusted(-2, -2, 2, 2).contains(pos)) {
            active_ = slider1_;
        } else if (handleRectFor(slider2_).adjusted(-2, -2, 2, 2).contains(pos)) {
            active_ = slider2_;
        }
        if (active_) {
            sendPress(active_, true);
            active_->raise();
            update();
        }
    }

    void mouseMoveEvent(QMouseEvent *e) override {
        const QPoint pos = e->position().toPoint();

        if (!active_) {
            sendHover(slider1_, hov1_, handleRectFor(slider1_).adjusted(-2, -2, 2, 2).contains(pos));
            sendHover(slider2_, hov2_, handleRectFor(slider2_).adjusted(-2, -2, 2, 2).contains(pos));
            return;
        }

        const int handleW = handleRectFor(active_).width();
        const int travel = std::max(1, width() - handleW);
        const double ratio = std::clamp(static_cast<double>(pos.x() - handleW / 2) / travel, 0.0, 1.0);
        int val = qRound(ratio * 10000);

        if (active_ == slider1_) {
            val = std::min(val, slider2_->sliderPosition());
        } else {
            val = std::max(val, slider1_->sliderPosition());
        }

        active_->setSliderPosition(val);
        updateHandleMasks();
        update();
    }

    void mouseReleaseEvent(QMouseEvent *e) override {
        if (e->button() == Qt::LeftButton && active_) {
            const QPoint pos = e->position().toPoint();
            sendPress(active_, false);

            sendHover(slider1_, hov1_, handleRectFor(slider1_).adjusted(-2, -2, 2, 2).contains(pos));
            sendHover(slider2_, hov2_, handleRectFor(slider2_).adjusted(-2, -2, 2, 2).contains(pos));

            active_ = nullptr;
            update();
        }
    }

    void leaveEvent(QEvent *) override {
        if (!active_) {
            sendHover(slider1_, hov1_, false);
            sendHover(slider2_, hov2_, false);
        }
    }

    void paintEvent(QPaintEvent *) override {
        QPainter p(this);

        const QRect r1 = handleRectFor(slider1_);
        const QRect r2 = handleRectFor(slider2_);
        const int x1 = std::min(r1.center().x(), r2.center().x());
        const int x2 = std::max(r1.center().x(), r2.center().x()) + 1;

        QStyleOptionSlider grooveOpt;
        grooveOpt.initFrom(this);
        grooveOpt.rect = rect();
        grooveOpt.minimum = 0;
        grooveOpt.maximum = 10000;
        grooveOpt.subControls = QStyle::SC_SliderGroove;
        grooveOpt.state = QStyle::State_Enabled | (active_ ? QStyle::State_Sunken : QStyle::State_None);

        // 1. Linker unselektierter Abschnitt: [0 .. x1]
        if (x1 > 0) {
            p.save();
            p.setClipRect(QRect(0, 0, x1, height()));
            grooveOpt.upsideDown = true;
            grooveOpt.sliderPosition = 0;
            grooveOpt.sliderValue = 0;
            style()->drawComplexControl(QStyle::CC_Slider, &grooveOpt, &p, nullptr);
            p.restore();
        }

        // 2. Mittlerer aktiver Abschnitt: [x1 .. x2]
        if (x2 > x1) {
            p.save();
            p.setClipRect(QRect(x1, 0, x2 - x1, height()));
            grooveOpt.upsideDown = false;
            grooveOpt.sliderPosition = 10000;
            grooveOpt.sliderValue = 10000;
            style()->drawComplexControl(QStyle::CC_Slider, &grooveOpt, &p, nullptr);
            p.restore();
        }

        // 3. Rechter unselektierter Abschnitt: [x2 .. width]
        if (width() > x2) {
            p.save();
            p.setClipRect(QRect(x2, 0, width() - x2, height()));
            grooveOpt.upsideDown = false;
            grooveOpt.sliderPosition = 0;
            grooveOpt.sliderValue = 0;
            style()->drawComplexControl(QStyle::CC_Slider, &grooveOpt, &p, nullptr);
            p.restore();
        }
    }

  private:
    HandleOnlySliderStyle *handle_style_ = nullptr;
    QSlider *slider1_ = nullptr;
    QSlider *slider2_ = nullptr;
    QSlider *active_ = nullptr;
    bool hov1_ = false;
    bool hov2_ = false;

    QRect handleRectFor(QSlider *s) const {
        QStyleOptionSlider opt;
        opt.initFrom(s);
        opt.rect = s->rect();
        opt.minimum = s->minimum();
        opt.maximum = s->maximum();
        opt.sliderPosition = s->sliderPosition();
        return style()->subControlRect(QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, s);
    }

    void updateHandleMasks() {
        for (QSlider *s : {slider1_, slider2_}) {
            const QRect hRect = handleRectFor(s);
            s->setMask(QRegion(hRect.adjusted(-2, -2, 2, 2)));
        }
    }

    void sendHover(QSlider *s, bool &state, bool hovered) {
        if (state == hovered) {
            return;
        }
        state = hovered;
        const QPointF c = handleRectFor(s).center();
        const QPointF out(-20.0, -20.0);
        if (hovered) {
            QHoverEvent enter(QEvent::HoverEnter, c, c, out);
            QCoreApplication::sendEvent(s, &enter);
            QHoverEvent move(QEvent::HoverMove, c, c, c);
            QCoreApplication::sendEvent(s, &move);
        } else {
            QHoverEvent leave(QEvent::HoverLeave, out, out, c);
            QCoreApplication::sendEvent(s, &leave);
        }
    }

    void sendPress(QSlider *s, bool pressed) {
        const QPointF c = handleRectFor(s).center();
        QMouseEvent ev(pressed ? QEvent::MouseButtonPress : QEvent::MouseButtonRelease, c, c, Qt::LeftButton, pressed ? Qt::LeftButton : Qt::NoButton, Qt::NoModifier);
        QCoreApplication::sendEvent(s, &ev);
    }
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("1:1 Vergleich: HandleOnlySliderStyle + 3-Abschnitte-Groove");
    window.resize(360, 120);

    auto *layout = new QVBoxLayout(&window);

    auto *realSlider = new QSlider(Qt::Horizontal);
    realSlider->setRange(0, 100);
    realSlider->setValue(50);

    auto *rangeTest = new NativeHandleRangeTest();

    layout->addWidget(realSlider);
    layout->addWidget(rangeTest);

    window.show();
    return app.exec();
}
