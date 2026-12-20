#include <QMouseEvent>
#include <QSignalSpy>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include "quappo/gui/range_slider.hpp"
#include "quappo/gui/range_slider_style.hpp"

class TestRangeSlider : public QObject {
    Q_OBJECT

  private:
    QPoint handleCenter(RangeSlider &slider, QStyle::SubControl sc, double v1, double v2, Qt::Orientation ori = Qt::Horizontal) {
        QStyleOptionRangeSlider opt;
        opt.initFrom(&slider);
        opt.rect = slider.rect();
        opt.orientation = ori;
        opt.first_visual_position = v1;
        opt.second_visual_position = v2;
        return slider.style()->subControlRect(RangeSliderStyle::CC_RangeSlider, &opt, sc, &slider).center();
    }

    void sendMousePress(RangeSlider &slider, const QPoint &localPos) {
        QMouseEvent ev(QEvent::MouseButtonPress, localPos, slider.mapToGlobal(localPos), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        QApplication::sendEvent(&slider, &ev);
    }

    void sendMouseMove(RangeSlider &slider, const QPoint &localPos, Qt::MouseButtons buttons = Qt::NoButton) {
        QMouseEvent ev(QEvent::MouseMove, localPos, slider.mapToGlobal(localPos), buttons == Qt::NoButton ? Qt::NoButton : Qt::LeftButton, buttons, Qt::NoModifier);
        QApplication::sendEvent(&slider, &ev);
    }

    void sendMouseRelease(RangeSlider &slider, const QPoint &localPos) {
        QMouseEvent ev(QEvent::MouseButtonRelease, localPos, slider.mapToGlobal(localPos), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        QApplication::sendEvent(&slider, &ev);
    }

  private slots:
    void initTestCase() {
        if (!qobject_cast<RangeSliderStyle *>(qApp->style())) {
            qApp->setStyle(new RangeSliderStyle(qApp->style()));
        }
    }

    void testInitialState() {
        RangeSlider slider;
        QCOMPARE(slider.from(), 0.0);
        QCOMPARE(slider.to(), 1.0);
        QCOMPARE(slider.effective_first_value(), 0.0);
        QCOMPARE(slider.effective_second_value(), 1.0);
        QCOMPARE(slider.crossing_enabled(), false);
        QCOMPARE(slider.handles_crossed(), false);
        QCOMPARE(slider.mirrored(), false);
        QCOMPARE(slider.live(), true);
        QCOMPARE(slider.horizontal(), true);
        QCOMPARE(slider.vertical(), false);
        QCOMPARE(slider.snap_mode(), RangeSlider::SnapMode::NoSnap);
    }

    void testClampingAndRangeChange() {
        RangeSlider slider;
        slider.set_from(10.0);
        slider.set_to(200.0);

        slider.set_values(-50.0, 500.0);
        QCOMPARE(slider.effective_first_value(), 10.0);
        QCOMPARE(slider.effective_second_value(), 200.0);

        // Ohne Crossing darf Handle 1 Handle 2 nicht überholen
        slider.set_values(150.0, 100.0);
        QCOMPARE(slider.effective_first_value(), 100.0);
        QCOMPARE(slider.effective_second_value(), 100.0);
        QCOMPARE(slider.handles_crossed(), false);
    }

    void testInvertedRange() {
        RangeSlider slider;
        slider.set_from(100.0);
        slider.set_to(0.0);
        slider.set_values(80.0, 20.0);

        QCOMPARE(slider.effective_first_value(), 80.0);
        QCOMPARE(slider.effective_second_value(), 20.0);
        QCOMPARE(slider.handles_crossed(), false);
    }

    void testCrossingEnabledAndDisabled() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_crossing_enabled(true);

        slider.set_values(80.0, 20.0);
        QCOMPARE(slider.handles_crossed(), true);
        QCOMPARE(slider.effective_first_value(), 20.0);
        QCOMPARE(slider.effective_second_value(), 80.0);

        // Beim Deaktivieren von Crossing werden die Werte getauscht
        slider.set_crossing_enabled(false);
        QCOMPARE(slider.handles_crossed(), false);
        QCOMPARE(slider.effective_first_value(), 20.0);
        QCOMPARE(slider.effective_second_value(), 80.0);
    }

    void testMouseDragAndGrooveClick() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_values(0.0, 100.0);
        slider.resize(200, 30);

        QSignalSpy firstMovedSpy(&slider, &RangeSlider::first_moved);
        QSignalSpy secondMovedSpy(&slider, &RangeSlider::second_moved);

        const QPoint h1Center = handleCenter(slider, QStyleOptionRangeSlider::SC_FirstHandle, 0.0, 1.0);
        const QPoint midPoint = slider.rect().center();

        // Echtes erstes Handle greifen und in die Mitte ziehen
        sendMousePress(slider, h1Center);
        sendMouseMove(slider, midPoint, Qt::LeftButton);
        sendMouseRelease(slider, midPoint);

        QVERIFY(firstMovedSpy.count() >= 1);
        QVERIFY(slider.effective_first_value() > 40.0 && slider.effective_first_value() < 60.0);

        // Klick auf den Groove rechts von der Mitte (x = 160) -> zweites Handle springt dorthin
        sendMousePress(slider, QPoint(160, midPoint.y()));
        sendMouseRelease(slider, QPoint(160, midPoint.y()));

        QVERIFY(secondMovedSpy.count() >= 1);
        QVERIFY(slider.effective_second_value() > 70.0 && slider.effective_second_value() < 90.0);
    }

    void testOverlappingHandlesSeparation() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_step_size(5.0);

        // Auch am Nullpunkt (0.0 / 0.0)
        slider.set_values(0.0, 0.0);
        QTest::keyClick(&slider, Qt::Key_Right);
        QCOMPARE(slider.effective_first_value(), 0.0);
        QCOMPARE(slider.effective_second_value(), 5.0);

        // In der Mitte (50.0 / 50.0) nach links
        slider.set_values(50.0, 50.0);
        QTest::keyClick(&slider, Qt::Key_Left);
        QCOMPARE(slider.effective_first_value(), 45.0);
        QCOMPARE(slider.effective_second_value(), 50.0);
    }

    void testKeyboardHomeAndEnd() {
        RangeSlider slider;
        slider.set_from(10.0);
        slider.set_to(90.0);
        slider.set_values(30.0, 70.0);
        slider.resize(200, 30);

        const QPoint h1Center = handleCenter(slider, QStyleOptionRangeSlider::SC_FirstHandle, 0.25, 0.75);
        const QPoint h2Center = handleCenter(slider, QStyleOptionRangeSlider::SC_SecondHandle, 0.25, 0.75);

        // Erstes Handle aktivieren und Home drücken -> springt auf from_ (10.0)
        sendMousePress(slider, h1Center);
        sendMouseRelease(slider, h1Center);
        QTest::keyClick(&slider, Qt::Key_Home);
        QCOMPARE(slider.effective_first_value(), 10.0);

        // Zweites Handle aktivieren und End drücken -> springt auf to_ (90.0)
        sendMousePress(slider, h2Center);
        sendMouseRelease(slider, h2Center);
        QTest::keyClick(&slider, Qt::Key_End);
        QCOMPARE(slider.effective_second_value(), 90.0);
    }
    void testWheelEventsAndOverlappedWheel() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_step_size(2.0);
        slider.set_values(40.0, 60.0);
        slider.resize(200, 30);

        auto sendWheel = [&](const QPoint &localPos, int angleY) {
            QWheelEvent ev(localPos, slider.mapToGlobal(localPos), QPoint(0, 0), QPoint(0, angleY), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
            QApplication::sendEvent(&slider, &ev);
        };

        const QPoint h2Center = handleCenter(slider, QStyleOptionRangeSlider::SC_SecondHandle, 0.4, 0.6);

        // Exakt über die Mitte des rechten Handles hovern und hochscrollen (+120)
        sendMouseMove(slider, h2Center);
        sendWheel(h2Center, 120);
        QCOMPARE(slider.effective_second_value(), 62.0);

        // Übereinanderliegende Handles per Mausrad auseinanderdrehen
        slider.set_values(50.0, 50.0);
        sendWheel(slider.rect().center(), 120);
        QCOMPARE(slider.effective_first_value(), 50.0);
        QCOMPARE(slider.effective_second_value(), 52.0);

        slider.set_values(50.0, 50.0);
        sendWheel(slider.rect().center(), -120);
        QCOMPARE(slider.effective_first_value(), 48.0);
        QCOMPARE(slider.effective_second_value(), 50.0);
    }

    void testMirroredMode() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_step_size(5.0);
        slider.set_values(20.0, 80.0);
        slider.set_mirrored_enabled(true);
        QCOMPARE(slider.mirrored(), true);

        // Im gespiegelten Modus verkleinert Key_Right den Wert
        QTest::keyClick(&slider, Qt::Key_Right);
        QCOMPARE(slider.effective_first_value(), 15.0);
    }

    void testVerticalOrientation() {
        RangeSlider slider(Qt::Vertical);
        QCOMPARE(slider.vertical(), true);
        QCOMPARE(slider.horizontal(), false);

        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_values(0.0, 100.0);
        slider.resize(30, 200);

        const QPoint h1Center = handleCenter(slider, QStyleOptionRangeSlider::SC_FirstHandle, 0.0, 1.0, Qt::Vertical);
        const QPoint midPoint = slider.rect().center();

        sendMousePress(slider, h1Center);
        sendMouseMove(slider, midPoint, Qt::LeftButton);
        sendMouseRelease(slider, midPoint);

        QVERIFY(slider.effective_first_value() > 40.0 && slider.effective_first_value() < 60.0);
    }

    void testSnapAlwaysAndSnapOnRelease() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_values(0.0, 100.0);
        slider.set_step_size(10.0);
        slider.resize(200, 30);

        const QPoint h1Center = handleCenter(slider, QStyleOptionRangeSlider::SC_FirstHandle, 0.0, 1.0);

        slider.set_snap_mode(RangeSlider::SnapMode::SnapAlways);
        sendMousePress(slider, h1Center);
        sendMouseMove(slider, QPoint(73, h1Center.y()), Qt::LeftButton);
        QCOMPARE(std::fmod(slider.effective_first_value(), 10.0), 0.0);
        sendMouseRelease(slider, QPoint(73, h1Center.y()));

        slider.set_values(0.0, 100.0);
        slider.set_snap_mode(RangeSlider::SnapMode::SnapOnRelease);
        sendMousePress(slider, h1Center);
        sendMouseMove(slider, QPoint(73, h1Center.y()), Qt::LeftButton);
        QVERIFY(!qFuzzyIsNull(std::fmod(slider.effective_first_value(), 10.0)));
        sendMouseRelease(slider, QPoint(73, h1Center.y()));
        QCOMPARE(std::fmod(slider.effective_first_value(), 10.0), 0.0);
    }

    void testLiveModeSignalBehavior() {
        RangeSlider slider;
        slider.set_from(0.0);
        slider.set_to(100.0);
        slider.set_values(0.0, 100.0);
        slider.set_live(false);
        slider.resize(200, 30);

        QSignalSpy firstMovedSpy(&slider, &RangeSlider::first_moved);
        const QPoint h1Center = handleCenter(slider, QStyleOptionRangeSlider::SC_FirstHandle, 0.0, 1.0);

        sendMousePress(slider, h1Center);
        sendMouseMove(slider, QPoint(80, h1Center.y()), Qt::LeftButton);
        QCOMPARE(firstMovedSpy.count(), 0);

        sendMouseRelease(slider, QPoint(80, h1Center.y()));
        QCOMPARE(firstMovedSpy.count(), 1);
    }
};

QTEST_MAIN(TestRangeSlider)
#include "test_range_slider.moc"
