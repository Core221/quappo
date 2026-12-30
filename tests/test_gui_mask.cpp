#include <QCheckBox>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QSettings>
#include <QSignalSpy>
#include <QSlider>
#include <QSpinBox>
#include <QtTest>

#include "quappo/gui/gui_mask.hpp"
#include "range_slider.hpp"

class TestGuiMask : public QObject {
    Q_OBJECT

  private slots:
    void initTestCase() {
        QCoreApplication::setOrganizationName("QuappoTest");
        QCoreApplication::setApplicationName("quappo_test");
        QSettings("Quappo", "quappo").clear();
    }

    void cleanup() {
        QSettings("Quappo", "quappo").clear();
    }

    void test_hsv_spinbox_and_slider_sync() {
        GuiMask dialog;
        QSignalSpy spy(&dialog, &GuiMask::settings_changed);

        auto *hue_min = dialog.findChild<QSpinBox *>("hue_min_spinbox");
        auto *hue_max = dialog.findChild<QSpinBox *>("hue_max_spinbox");
        auto *hue_slider = dialog.findChild<RangeSlider *>("hue_slider");

        QVERIFY(hue_min != nullptr);
        QVERIFY(hue_max != nullptr);
        QVERIFY(hue_slider != nullptr);

        hue_min->setValue(30);
        hue_max->setValue(120);

        QCOMPARE(qRound(hue_slider->effectiveFirstValue()), 30);   // <-- camelCase
        QCOMPARE(qRound(hue_slider->effectiveSecondValue()), 120); // <-- camelCase
        QCOMPARE(dialog.current_settings().hue_min_, 30);
        QCOMPARE(dialog.current_settings().hue_max_, 120);
        QVERIFY(spy.count() >= 2);
    }

    void test_filter_odd_values_and_enabling() {
        GuiMask dialog;

        auto *median_cb = dialog.findChild<QCheckBox *>("median_filter_checkbox");
        auto *median_spin = dialog.findChild<QSpinBox *>("median_filter_size_spinbox");
        auto *median_slider = dialog.findChild<QSlider *>("median_filter_slider");

        QVERIFY(median_cb != nullptr);
        QVERIFY(median_spin != nullptr);
        QVERIFY(median_slider != nullptr);

        // Standardmäßig deaktiviert
        QVERIFY(!median_cb->isChecked());
        QVERIFY(!median_spin->isEnabled());
        QVERIFY(!median_slider->isEnabled());

        // Aktivieren -> Controls werden freigeschaltet
        median_cb->setChecked(true);
        QVERIFY(median_spin->isEnabled());
        QVERIFY(median_slider->isEnabled());

        // Gerade Zahl über Slider erzwingt ungerade Zahl
        median_slider->setValue(6);
        QCOMPARE(median_slider->value(), 7);
        QCOMPARE(median_spin->value(), 7);
        QCOMPARE(dialog.current_settings().median_filter_size_, 7);
    }

    void test_use_current_frame_button() {
        GuiMask dialog;

        auto *frame_radio = dialog.findChild<QRadioButton *>("frame_background_radio_button");
        auto *frame_spin = dialog.findChild<QSpinBox *>("background_frame_spinbox");
        auto *use_btn = dialog.findChild<QPushButton *>("use_current_frame_button");

        QVERIFY(frame_radio != nullptr);
        QVERIFY(frame_spin != nullptr);
        QVERIFY(use_btn != nullptr);

        dialog.on_total_frames_changed(500);
        dialog.on_current_frame_changed(142);

        frame_radio->setChecked(true);
        QVERIFY(use_btn->isEnabled());

        use_btn->click();
        QCOMPARE(frame_spin->value(), 142);
        QCOMPARE(dialog.current_settings().background_frame_, 142);
    }

    void test_cancel_reverts_changes() {
        GuiMask dialog;
        auto *hue_min = dialog.findChild<QSpinBox *>("hue_min_spinbox");
        auto *cancel_btn = dialog.findChild<QPushButton *>("cancel_button");

        QVERIFY(hue_min != nullptr);
        QVERIFY(cancel_btn != nullptr);

        // Ausgangszustand beim Öffnen ist hue_min = 0
        dialog.show_mask_settings();
        hue_min->setValue(85);
        QCOMPARE(dialog.current_settings().hue_min_, 85);

        // Cancel muss auf 0 zurücksetzen
        cancel_btn->click();
        QCOMPARE(dialog.current_settings().hue_min_, 0);
        QCOMPARE(hue_min->value(), 0);
    }

    void test_save_persists_settings() {
        {
            GuiMask dialog;
            auto *sat_min = dialog.findChild<QSpinBox *>("saturation_min_spinbox");
            auto *save_btn = dialog.findChild<QPushButton *>("save_button");

            QVERIFY(sat_min != nullptr);
            QVERIFY(save_btn != nullptr);

            dialog.show_mask_settings();
            sat_min->setValue(44);
            save_btn->click();
        }

        // Neuer Dialog lädt gespeicherten Wert
        GuiMask reloaded_dialog;
        QCOMPARE(reloaded_dialog.current_settings().saturation_min_, 44);
    }
};

void test_hsv_clamping_limits() {
    GuiMask dialog;

    auto *hue_min = dialog.findChild<QSpinBox *>("hue_min_spinbox");
    auto *hue_max = dialog.findChild<QSpinBox *>("hue_max_spinbox");

    hue_max->setValue(100);
    // Versuch, min größer als max zu setzen -> wird auf max (100) begrenzt
    hue_min->setValue(150);
    QCOMPARE(hue_min->value(), 100);

    // Versuch, max kleiner als min zu setzen -> wird auf min (100) begrenzt
    hue_max->setValue(50);
    QCOMPARE(hue_max->value(), 100);
}

void test_hsv_reset_button_only_resets_hsv() {
    GuiMask dialog;

    auto *hue_min = dialog.findChild<QSpinBox *>("hue_min_spinbox");
    auto *sat_max = dialog.findChild<QSpinBox *>("saturation_max_spinbox");
    auto *val_min = dialog.findChild<QSpinBox *>("value_min_spinbox");
    auto *median_cb = dialog.findChild<QCheckBox *>("median_filter_checkbox");
    auto *hsv_reset_btn = dialog.findChild<QPushButton *>("hsv_reset_button");

    hue_min->setValue(40);
    sat_max->setValue(180);
    val_min->setValue(25);
    median_cb->setChecked(true);

    hsv_reset_btn->click();

    const MaskConfig cfg = dialog.current_settings();
    QCOMPARE(cfg.hue_min_, 0);
    QCOMPARE(cfg.hue_max_, 179);
    QCOMPARE(cfg.saturation_min_, 0);
    QCOMPARE(cfg.saturation_max_, 255);
    QCOMPARE(cfg.value_min_, 0);
    QCOMPARE(cfg.value_max_, 255);
    // Filter-Einstellung darf vom HSV-Reset nicht berührt werden
    QVERIFY(cfg.median_filter_enabled_);
}

void test_global_reset_settings_button() {
    GuiMask dialog;
    QSignalSpy spy(&dialog, &GuiMask::settings_changed);

    dialog.findChild<QSpinBox *>("hue_min_spinbox")->setValue(50);
    dialog.findChild<QCheckBox *>("gaussian_filter_checkbox")->setChecked(true);
    dialog.findChild<QSpinBox *>("gaussian_filter_size_spinbox")->setValue(9);
    dialog.findChild<QRadioButton *>("image_background_radio_button")->setChecked(true);
    dialog.findChild<QLineEdit *>("background_image_edit")->setText("/tmp/test.png");

    spy.clear();
    dialog.findChild<QPushButton *>("reset_settings_button")->click();

    const MaskConfig cfg = dialog.current_settings();
    QCOMPARE(cfg.hue_min_, 0);
    QCOMPARE(cfg.hue_max_, 179);
    QVERIFY(!cfg.gaussian_filter_enabled_);
    QCOMPARE(cfg.gaussian_filter_size_, 3);
    QCOMPARE(cfg.background_mode_, 0);
    QCOMPARE(cfg.background_image_path_, std::string(""));
    // Dank is_updating_ui_ darf nur ein einziges gebündeltes Signal gefeuert werden
    QCOMPARE(spy.count(), 1);
}

void test_all_filters_independently() {
    GuiMask dialog;

    const struct {
        const char *cb_name;
        const char *spin_name;
        int test_val;
        int expected_odd;
    } filters[] = {
        {"median_filter_checkbox", "median_filter_size_spinbox", 4, 5},
        {"gaussian_filter_checkbox", "gaussian_filter_size_spinbox", 8, 9},
        {"opening_checkbox", "opening_size_spinbox", 10, 11},
        {"closing_checkbox", "closing_size_spinbox", 12, 13},
    };

    for (const auto &f : filters) {
        auto *cb = dialog.findChild<QCheckBox *>(f.cb_name);
        auto *spin = dialog.findChild<QSpinBox *>(f.spin_name);
        QVERIFY(cb != nullptr);
        QVERIFY(spin != nullptr);

        cb->setChecked(true);
        spin->setValue(f.test_val);
        QCOMPARE(spin->value(), f.expected_odd);
    }

    const MaskConfig cfg = dialog.current_settings();
    QVERIFY(cfg.median_filter_enabled_ && cfg.median_filter_size_ == 5);
    QVERIFY(cfg.gaussian_filter_enabled_ && cfg.gaussian_filter_size_ == 9);
    QVERIFY(cfg.opening_enabled_ && cfg.opening_size_ == 11);
    QVERIFY(cfg.closing_enabled_ && cfg.closing_size_ == 13);
}

void test_background_modes_enable_disable_controls() {
    GuiMask dialog;

    auto *none_radio = dialog.findChild<QRadioButton *>("no_background_radio_button");
    auto *img_radio = dialog.findChild<QRadioButton *>("image_background_radio_button");
    auto *frame_radio = dialog.findChild<QRadioButton *>("frame_background_radio_button");

    auto *img_edit = dialog.findChild<QLineEdit *>("background_image_edit");
    auto *browse_btn = dialog.findChild<QPushButton *>("background_browse_button");
    auto *frame_spin = dialog.findChild<QSpinBox *>("background_frame_spinbox");
    auto *use_frame_btn = dialog.findChild<QPushButton *>("use_current_frame_button");

    // Standard: None
    QVERIFY(none_radio->isChecked());
    QVERIFY(!img_edit->isEnabled());
    QVERIFY(!browse_btn->isEnabled());
    QVERIFY(!frame_spin->isEnabled());
    QVERIFY(!use_frame_btn->isEnabled());

    // Modus: From Image
    img_radio->setChecked(true);
    QVERIFY(img_edit->isEnabled());
    QVERIFY(browse_btn->isEnabled());
    QVERIFY(!frame_spin->isEnabled());
    QVERIFY(!use_frame_btn->isEnabled());
    QCOMPARE(dialog.current_settings().background_mode_, 1);

    // Modus: From Frame
    frame_radio->setChecked(true);
    QVERIFY(!img_edit->isEnabled());
    QVERIFY(!browse_btn->isEnabled());
    QVERIFY(frame_spin->isEnabled());
    QVERIFY(use_frame_btn->isEnabled());
    QCOMPARE(dialog.current_settings().background_mode_, 2);
}

void test_signals_pipette_and_video_seek() {
    GuiMask dialog;

    QSignalSpy pipette_spy(&dialog, &GuiMask::pipette_button_clicked);
    QSignalSpy seek_spy(&dialog, &GuiMask::seek_frame);

    dialog.findChild<QPushButton *>("pipette_button")->click();
    QCOMPARE(pipette_spy.count(), 1);

    dialog.on_total_frames_changed(200);
    auto *video_slider = dialog.findChild<QSlider *>("video_slider");
    video_slider->setValue(75);
    emit video_slider->sliderReleased();

    QCOMPARE(seek_spy.count(), 1);
    QCOMPARE(seek_spy.takeFirst().at(0).toInt(), 75);
}

void test_reopening_visible_dialog_keeps_initial_snapshot() {
    GuiMask dialog;
    auto *hue_min = dialog.findChild<QSpinBox *>("hue_min_spinbox");
    auto *cancel_btn = dialog.findChild<QPushButton *>("cancel_button");

    // Dialog öffnen (Ausgangswert ist 0)
    dialog.show_mask_settings();
    hue_min->setValue(60);

    // Erneuter Aufruf bei bereits sichtbarem Dialog darf initial_config_ nicht überschreiben
    dialog.show_mask_settings();
    hue_min->setValue(90);

    // Cancel muss immer noch auf den allerersten Stand (0) zurücksetzen
    cancel_btn->click();
    QCOMPARE(dialog.current_settings().hue_min_, 0);
    QCOMPARE(hue_min->value(), 0);
}

QTEST_MAIN(TestGuiMask)
#include "test_gui_mask.moc"
