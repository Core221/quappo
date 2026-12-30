#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QSettings>
#include <QSignalSpy>
#include <QSlider>
#include <QSpinBox>
#include <QTimer>
#include <QtTest>

#include "quappo/gui/gui_tracker.hpp"

class TestGuiTracker : public QObject {
    Q_OBJECT

  private slots:
    void initTestCase() {
        QSettings("Quappo", "quappo").clear();
    }

    void cleanup() {
        QSettings("Quappo", "quappo").clear();
    }

    void test_calibration_calculation_and_unit_conversion() {
        GuiTracker dialog;

        auto *ref_spin = dialog.findChild<QDoubleSpinBox *>("calibration_reference_distance_spinbox");
        auto *ref_unit = dialog.findChild<QComboBox *>("calibration_reference_unit_combo");
        auto *status_lbl = dialog.findChild<QLabel *>("calibration_status_label");
        auto *dist_spin = dialog.findChild<QDoubleSpinBox *>("assignment_distance_spinbox");
        auto *dist_unit = dialog.findChild<QComboBox *>("assignment_distance_unit_combo");

        QVERIFY(ref_spin && ref_unit && status_lbl && dist_spin && dist_unit);

        // Referenz: 10 cm (= 100 mm) entsprechen 200 px -> 0.5 mm/px
        ref_spin->setValue(10.0);
        ref_unit->setCurrentText("cm");
        dialog.set_calibration_distance(200.0);

        const TrackerConfig cfg = dialog.current_settings();
        QVERIFY(cfg.calibration_valid_);
        QCOMPARE(cfg.calibration_pixel_distance_, 200.0);
        QCOMPARE(cfg.calibration_scale_, 0.5);
        QCOMPARE(status_lbl->text(), QString("Status: Calibrated"));

        // Suchdistanz auf 25 mm stellen -> bei 0.5 mm/px müssen das exakt 50 px sein
        dist_unit->setCurrentText("mm");
        dist_spin->setValue(25.0);
        QCOMPARE(dialog.current_settings().assignment_distance_px_, 50.0);
    }

    void test_recalibration_on_reference_change() {
        GuiTracker dialog;
        auto *ref_spin = dialog.findChild<QDoubleSpinBox *>("calibration_reference_distance_spinbox");
        auto *ref_unit = dialog.findChild<QComboBox *>("calibration_reference_unit_combo");

        ref_spin->setValue(10.0);
        ref_unit->setCurrentText("cm");         // 100 mm
        dialog.set_calibration_distance(100.0); // -> 1.0 mm/px
        QCOMPARE(dialog.current_settings().calibration_scale_, 1.0);

        // Referenz nachträglich auf 20 cm (= 200 mm) ändern -> Skala aktualisiert sich auf 2.0 mm/px
        ref_spin->setValue(20.0);
        QCOMPARE(dialog.current_settings().calibration_scale_, 2.0);
    }

    void test_real_units_blocked_when_uncalibrated() {
        GuiTracker dialog;
        auto *dist_unit = dialog.findChild<QComboBox *>("assignment_distance_unit_combo");
        QVERIFY(!dialog.current_settings().calibration_valid_);

        // Modale QMessageBox im Test automatisch schließen
        QTimer::singleShot(50, []() {
            if (auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget())) {
                box->accept();
            }
        });

        // Versuch "mm" (Index 1) auszuwählen -> muss zurück auf "px" (Index 0) springen
        dist_unit->setCurrentIndex(1);
        QCOMPARE(dist_unit->currentIndex(), 0);
    }

    void test_line_tool_sets_px_distance() {
        GuiTracker dialog;
        auto *dist_spin = dialog.findChild<QDoubleSpinBox *>("assignment_distance_spinbox");
        auto *dist_unit = dialog.findChild<QComboBox *>("assignment_distance_unit_combo");

        dialog.set_measured_assignment_distance(135.5);

        QCOMPARE(dist_unit->currentIndex(), 0); // px
        QCOMPARE(dist_spin->value(), 135.5);
        QCOMPARE(dialog.current_settings().assignment_distance_px_, 135.5);
    }

    void test_recovery_slider_spinbox_and_enabling() {
        GuiTracker dialog;
        auto *cb = dialog.findChild<QCheckBox *>("lost_object_recovery_checkbox");
        auto *slider = dialog.findChild<QSlider *>("lost_object_timeout_slider");
        auto *spin = dialog.findChild<QSpinBox *>("lost_object_timeout_spinbox");

        QVERIFY(cb && slider && spin);

        // Standardmäßig aktiv
        QVERIFY(cb->isChecked());
        QVERIFY(slider->isEnabled());
        QVERIFY(spin->isEnabled());

        // Deaktivieren graut Slider und SpinBox aus
        cb->setChecked(false);
        QVERIFY(!slider->isEnabled());
        QVERIFY(!spin->isEnabled());

        // Aktivieren und Synchronisation prüfen
        cb->setChecked(true);
        slider->setValue(120);
        QCOMPARE(spin->value(), 120);

        spin->setValue(45);
        QCOMPARE(slider->value(), 45);
        QCOMPARE(dialog.current_settings().lost_object_timeout_frames_, 45);
    }

    void test_signals_for_line_tools() {
        GuiTracker dialog;
        QSignalSpy cal_spy(&dialog, &GuiTracker::calibration_line_requested);
        QSignalSpy line_spy(&dialog, &GuiTracker::line_tool_requested);

        dialog.findChild<QPushButton *>("calibration_draw_line_button")->click();
        QCOMPARE(cal_spy.count(), 1);

        dialog.findChild<QPushButton *>("line_tool_button")->click();
        QCOMPARE(line_spy.count(), 1);
    }

    void test_save_cancel_and_reset() {
        {
            GuiTracker dialog;
            auto *method = dialog.findChild<QComboBox *>("assignment_method_combo");
            auto *save_btn = dialog.findChild<QPushButton *>("save_button");
            auto *cancel_btn = dialog.findChild<QPushButton *>("cancel_button");

            dialog.show_tracker_settings();
            method->setCurrentIndex(1); // Hungarian
            QCOMPARE(dialog.current_settings().assignment_method_, 1);

            // Cancel stellt Ausgangszustand (0) wieder her
            cancel_btn->click();
            QCOMPARE(dialog.current_settings().assignment_method_, 0);

            // Jetzt ändern und speichern
            dialog.show_tracker_settings();
            method->setCurrentIndex(1);
            save_btn->click();
        }

        // Neuer Dialog lädt gespeicherten Zustand
        GuiTracker reloaded;
        QCOMPARE(reloaded.current_settings().assignment_method_, 1);

        // Globaler Reset setzt wieder auf Defaults zurück
        reloaded.findChild<QPushButton *>("reset_settings_button")->click();
        QCOMPARE(reloaded.current_settings().assignment_method_, 0);
        QCOMPARE(reloaded.current_settings().lost_object_timeout_frames_, 30);
    }
};

QTEST_MAIN(TestGuiTracker)
#include "test_gui_tracker.moc"
