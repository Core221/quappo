#include "quappo/gui/gui_mask.hpp"

#include <QFileDialog>
#include <QSettings>
#include <QSignalBlocker>
#include <algorithm>

GuiMask::GuiMask(QWidget *parent) : QDialog(parent), ui(new Ui::GuiMask) {
    ui->setupUi(this);
    init_range_sliders();
    init_connections();
    load_settings();
}

GuiMask::~GuiMask() {
    delete ui;
}

void GuiMask::show_mask_settings() {
    if (!isVisible()) {
        initial_config_ = current_settings();
        if (qApp && !qApp->styleSheet().isEmpty()) {
            for (auto *slider : findChildren<RangeSlider *>()) {
                if (slider->styleSheet().isEmpty()) {
                    slider->setStyleSheet(QStringLiteral("/* inherit app qss */"));
                }
            }
        }
    }
    show();
    raise();
    activateWindow();
}

void GuiMask::reject() {
    apply_config(initial_config_);
    emit_current_settings();
    QDialog::reject();
}

int GuiMask::ensure_odd(int value, int min_val, int max_val) {
    value = std::clamp(value, min_val, max_val);
    if (value % 2 == 0) {
        value = (value < max_val) ? value + 1 : value - 1;
    }
    return value;
}

void GuiMask::init_range_sliders() {
    ui->hue_slider->setFrom(0.0);
    ui->hue_slider->setTo(179.0);
    ui->hue_slider->setStepSize(1.0);
    ui->hue_slider->setSnapMode(RangeSlider::SnapMode::SnapAlways);
    ui->hue_slider->setValues(0.0, 179.0);

    ui->saturation_slider->setFrom(0.0);
    ui->saturation_slider->setTo(255.0);
    ui->saturation_slider->setStepSize(1.0);
    ui->saturation_slider->setSnapMode(RangeSlider::SnapMode::SnapAlways);
    ui->saturation_slider->setValues(0.0, 255.0);

    ui->value_slider->setFrom(0.0);
    ui->value_slider->setTo(255.0);
    ui->value_slider->setStepSize(1.0);
    ui->value_slider->setSnapMode(RangeSlider::SnapMode::SnapAlways);
    ui->value_slider->setValues(0.0, 255.0);
}

void GuiMask::init_connections() {
    // --- HSV RangeSliders <-> SpinBoxes ---
    auto bind_hsv_channel = [this](RangeSlider *slider, QSpinBox *min_box, QSpinBox *max_box, int max_limit) {
        connect(slider, &RangeSlider::firstMoved, this, [this, slider, min_box]() {
            QSignalBlocker b(min_box);
            min_box->setValue(qRound(slider->effectiveFirstValue()));
            emit_current_settings();
        });
        connect(slider, &RangeSlider::secondMoved, this, [this, slider, max_box]() {
            QSignalBlocker b(max_box);
            max_box->setValue(qRound(slider->effectiveSecondValue()));
            emit_current_settings();
        });
        connect(min_box, &QSpinBox::valueChanged, this, [this, slider, min_box, max_box](int value) {
            const int clamped = std::clamp(value, 0, max_box->value());
            if (clamped != value) {
                QSignalBlocker b(min_box);
                min_box->setValue(clamped);
            }
            slider->setValues(clamped, max_box->value());
            emit_current_settings();
        });
        connect(max_box, &QSpinBox::valueChanged, this, [this, slider, min_box, max_box, max_limit](int value) {
            const int clamped = std::clamp(value, min_box->value(), max_limit);
            if (clamped != value) {
                QSignalBlocker b(max_box);
                max_box->setValue(clamped);
            }
            slider->setValues(min_box->value(), clamped);
            emit_current_settings();
        });
    };

    bind_hsv_channel(ui->hue_slider, ui->hue_min_spinbox, ui->hue_max_spinbox, 179);
    bind_hsv_channel(ui->saturation_slider, ui->saturation_min_spinbox, ui->saturation_max_spinbox, 255);
    bind_hsv_channel(ui->value_slider, ui->value_min_spinbox, ui->value_max_spinbox, 255);

    // --- Filter Checkboxes, SpinBoxes & Sliders ---
    auto bind_filter = [this](QCheckBox *checkbox, QSpinBox *spinbox, QSlider *slider) {
        connect(checkbox, &QCheckBox::toggled, this, [this, spinbox, slider](bool checked) {
            spinbox->setEnabled(checked);
            slider->setEnabled(checked);
            emit_current_settings();
        });
        connect(slider, &QSlider::valueChanged, this, [this, slider, spinbox](int value) {
            const int odd = ensure_odd(value, slider->minimum(), slider->maximum());
            {
                QSignalBlocker b1(slider);
                QSignalBlocker b2(spinbox);
                slider->setValue(odd);
                spinbox->setValue(odd);
            }
            emit_current_settings();
        });
        connect(spinbox, &QSpinBox::valueChanged, this, [this, slider, spinbox](int value) {
            const int odd = ensure_odd(value, spinbox->minimum(), spinbox->maximum());
            {
                QSignalBlocker b1(spinbox);
                QSignalBlocker b2(slider);
                spinbox->setValue(odd);
                slider->setValue(odd);
            }
            emit_current_settings();
        });
    };

    bind_filter(ui->median_filter_checkbox, ui->median_filter_size_spinbox, ui->median_filter_slider);
    bind_filter(ui->gaussian_filter_checkbox, ui->gaussian_filter_size_spinbox, ui->gaussian_filter_slider);
    bind_filter(ui->opening_checkbox, ui->opening_size_spinbox, ui->opening_slider);
    bind_filter(ui->closing_checkbox, ui->closing_size_spinbox, ui->closing_slider);

    // --- Video Slider ---
    connect(ui->video_slider, &QSlider::sliderReleased, this, [this]() { emit seek_frame(ui->video_slider->value()); });

    // --- Background Controls ---
    connect(ui->no_background_radio_button, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) {
            update_background_controls();
            emit_current_settings();
        }
    });
    connect(ui->image_background_radio_button, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) {
            update_background_controls();
            emit_current_settings();
        }
    });
    connect(ui->frame_background_radio_button, &QRadioButton::toggled, this, [this](bool checked) {
        if (checked) {
            update_background_controls();
            emit_current_settings();
        }
    });

    connect(ui->background_image_edit, &QLineEdit::editingFinished, this, &GuiMask::emit_current_settings);
    connect(ui->background_frame_spinbox, &QSpinBox::valueChanged, this, &GuiMask::emit_current_settings);

    connect(ui->background_browse_button, &QPushButton::clicked, this, [this]() {
        const QString file_name = QFileDialog::getOpenFileName(this, "Choose background file", "", "Bilder (*.png *.jpg *.jpeg *.bmp);;Alle Dateien (*)");
        if (!file_name.isEmpty()) {
            ui->background_image_edit->setText(file_name);
            emit_current_settings();
        }
    });

    connect(ui->use_current_frame_button, &QPushButton::clicked, this, [this]() { ui->background_frame_spinbox->setValue(ui->video_slider->value()); });

    // --- Action Buttons ---
    connect(ui->pipette_button, &QPushButton::clicked, this, &GuiMask::pipette_button_clicked);

    connect(ui->hsv_reset_button, &QPushButton::clicked, this, [this]() {
        is_updating_ui_ = true;
        ui->hue_min_spinbox->setValue(0);
        ui->hue_max_spinbox->setValue(179);
        ui->saturation_min_spinbox->setValue(0);
        ui->saturation_max_spinbox->setValue(255);
        ui->value_min_spinbox->setValue(0);
        ui->value_max_spinbox->setValue(255);
        ui->hue_slider->setValues(0, 179);
        ui->saturation_slider->setValues(0, 255);
        ui->value_slider->setValues(0, 255);
        is_updating_ui_ = false;
        emit_current_settings();
    });

    connect(ui->reset_settings_button, &QPushButton::clicked, this, &GuiMask::reset_settings);

    connect(ui->save_button, &QPushButton::clicked, this, [this]() {
        save_settings();
        initial_config_ = current_settings();
        accept();
    });

    connect(ui->cancel_button, &QPushButton::clicked, this, &GuiMask::reject);
}

void GuiMask::apply_config(const MaskConfig &c) {
    is_updating_ui_ = true;

    ui->hue_min_spinbox->setValue(c.hue_min_);
    ui->hue_max_spinbox->setValue(c.hue_max_);
    ui->hue_slider->setValues(c.hue_min_, c.hue_max_);

    ui->saturation_min_spinbox->setValue(c.saturation_min_);
    ui->saturation_max_spinbox->setValue(c.saturation_max_);
    ui->saturation_slider->setValues(c.saturation_min_, c.saturation_max_);

    ui->value_min_spinbox->setValue(c.value_min_);
    ui->value_max_spinbox->setValue(c.value_max_);
    ui->value_slider->setValues(c.value_min_, c.value_max_);

    const int median_size = ensure_odd(c.median_filter_size_);
    ui->median_filter_checkbox->setChecked(c.median_filter_enabled_);
    ui->median_filter_size_spinbox->setValue(median_size);
    ui->median_filter_slider->setValue(median_size);

    const int gaussian_size = ensure_odd(c.gaussian_filter_size_);
    ui->gaussian_filter_checkbox->setChecked(c.gaussian_filter_enabled_);
    ui->gaussian_filter_size_spinbox->setValue(gaussian_size);
    ui->gaussian_filter_slider->setValue(gaussian_size);

    const int opening_size = ensure_odd(c.opening_size_);
    ui->opening_checkbox->setChecked(c.opening_enabled_);
    ui->opening_size_spinbox->setValue(opening_size);
    ui->opening_slider->setValue(opening_size);

    const int closing_size = ensure_odd(c.closing_size_);
    ui->closing_checkbox->setChecked(c.closing_enabled_);
    ui->closing_size_spinbox->setValue(closing_size);
    ui->closing_slider->setValue(closing_size);

    ui->no_background_radio_button->setChecked(c.background_mode_ == 0);
    ui->image_background_radio_button->setChecked(c.background_mode_ == 1);
    ui->frame_background_radio_button->setChecked(c.background_mode_ == 2);
    ui->background_image_edit->setText(QString::fromStdString(c.background_image_path_));
    ui->background_frame_spinbox->setValue(c.background_frame_);

    update_filter_controls();
    update_background_controls();

    is_updating_ui_ = false;
}

void GuiMask::update_background_controls() {
    const bool is_image = ui->image_background_radio_button->isChecked();
    const bool is_frame = ui->frame_background_radio_button->isChecked();

    ui->background_image_edit->setEnabled(is_image);
    ui->background_browse_button->setEnabled(is_image);
    ui->background_frame_spinbox->setEnabled(is_frame);
    ui->use_current_frame_button->setEnabled(is_frame);
}

void GuiMask::update_filter_controls() {
    ui->median_filter_size_spinbox->setEnabled(ui->median_filter_checkbox->isChecked());
    ui->median_filter_slider->setEnabled(ui->median_filter_checkbox->isChecked());

    ui->gaussian_filter_size_spinbox->setEnabled(ui->gaussian_filter_checkbox->isChecked());
    ui->gaussian_filter_slider->setEnabled(ui->gaussian_filter_checkbox->isChecked());

    ui->opening_size_spinbox->setEnabled(ui->opening_checkbox->isChecked());
    ui->opening_slider->setEnabled(ui->opening_checkbox->isChecked());

    ui->closing_size_spinbox->setEnabled(ui->closing_checkbox->isChecked());
    ui->closing_slider->setEnabled(ui->closing_checkbox->isChecked());
}

MaskConfig GuiMask::current_settings() const {
    MaskConfig c;
    c.hue_min_ = ui->hue_min_spinbox->value();
    c.hue_max_ = ui->hue_max_spinbox->value();
    c.saturation_min_ = ui->saturation_min_spinbox->value();
    c.saturation_max_ = ui->saturation_max_spinbox->value();
    c.value_min_ = ui->value_min_spinbox->value();
    c.value_max_ = ui->value_max_spinbox->value();

    c.median_filter_enabled_ = ui->median_filter_checkbox->isChecked();
    c.median_filter_size_ = ui->median_filter_size_spinbox->value();

    c.gaussian_filter_enabled_ = ui->gaussian_filter_checkbox->isChecked();
    c.gaussian_filter_size_ = ui->gaussian_filter_size_spinbox->value();

    c.opening_enabled_ = ui->opening_checkbox->isChecked();
    c.opening_size_ = ui->opening_size_spinbox->value();

    c.closing_enabled_ = ui->closing_checkbox->isChecked();
    c.closing_size_ = ui->closing_size_spinbox->value();

    if (ui->image_background_radio_button->isChecked()) {
        c.background_mode_ = 1;
    } else if (ui->frame_background_radio_button->isChecked()) {
        c.background_mode_ = 2;
    } else {
        c.background_mode_ = 0;
    }

    c.background_image_path_ = ui->background_image_edit->text().toStdString();
    c.background_frame_ = ui->background_frame_spinbox->value();

    return c;
}

void GuiMask::emit_current_settings() {
    if (is_updating_ui_) {
        return;
    }
    emit settings_changed(current_settings());
}

void GuiMask::save_settings() {
    QSettings settings("Quappo", "quappo");
    const MaskConfig c = current_settings();

    settings.setValue("hsv/hue_min", c.hue_min_);
    settings.setValue("hsv/hue_max", c.hue_max_);
    settings.setValue("hsv/sat_min", c.saturation_min_);
    settings.setValue("hsv/sat_max", c.saturation_max_);
    settings.setValue("hsv/val_min", c.value_min_);
    settings.setValue("hsv/val_max", c.value_max_);

    settings.setValue("median/enabled", c.median_filter_enabled_);
    settings.setValue("median/size", c.median_filter_size_);

    settings.setValue("gaussian/enabled", c.gaussian_filter_enabled_);
    settings.setValue("gaussian/size", c.gaussian_filter_size_);

    settings.setValue("opening/enabled", c.opening_enabled_);
    settings.setValue("opening/size", c.opening_size_);

    settings.setValue("closing/enabled", c.closing_enabled_);
    settings.setValue("closing/size", c.closing_size_);

    settings.setValue("background/none", c.background_mode_ == 0);
    settings.setValue("background/image", c.background_mode_ == 1);
    settings.setValue("background/frame", c.background_mode_ == 2);
    settings.setValue("background/image_path", QString::fromStdString(c.background_image_path_));
    settings.setValue("background/frame_number", c.background_frame_);

    settings.sync();
}

void GuiMask::load_settings() {
    QSettings settings("Quappo", "quappo");
    MaskConfig c;

    c.hue_min_ = settings.value("hsv/hue_min", 0).toInt();
    c.hue_max_ = settings.value("hsv/hue_max", 179).toInt();
    c.saturation_min_ = settings.value("hsv/sat_min", 0).toInt();
    c.saturation_max_ = settings.value("hsv/sat_max", 255).toInt();
    c.value_min_ = settings.value("hsv/val_min", 0).toInt();
    c.value_max_ = settings.value("hsv/val_max", 255).toInt();

    c.median_filter_enabled_ = settings.value("median/enabled", false).toBool();
    c.median_filter_size_ = settings.value("median/size", 3).toInt();

    c.gaussian_filter_enabled_ = settings.value("gaussian/enabled", false).toBool();
    c.gaussian_filter_size_ = settings.value("gaussian/size", 3).toInt();

    c.opening_enabled_ = settings.value("opening/enabled", false).toBool();
    c.opening_size_ = settings.value("opening/size", 3).toInt();

    c.closing_enabled_ = settings.value("closing/enabled", false).toBool();
    c.closing_size_ = settings.value("closing/size", 3).toInt();

    if (settings.value("background/image", false).toBool()) {
        c.background_mode_ = 1;
    } else if (settings.value("background/frame", false).toBool()) {
        c.background_mode_ = 2;
    } else {
        c.background_mode_ = 0;
    }

    c.background_image_path_ = settings.value("background/image_path", "").toString().toStdString();
    c.background_frame_ = settings.value("background/frame_number", 0).toInt();

    apply_config(c);
    initial_config_ = current_settings();
    emit_current_settings();
}

void GuiMask::reset_settings() {
    apply_config(MaskConfig{}); // Nutzt direkt die Default-Werte aus mask_config.hpp!
    emit_current_settings();
}

void GuiMask::on_current_frame_changed(int value) {
    if (!ui->video_slider->isSliderDown()) {
        ui->video_slider->setValue(value);
    }
}

void GuiMask::on_total_frames_changed(int value) {
    const int max_frame = std::max(0, value - 1);
    ui->video_slider->setRange(0, max_frame);
    ui->background_frame_spinbox->setRange(0, max_frame);
}

void GuiMask::on_mask_settings_requested() {
    emit_current_settings();
}
