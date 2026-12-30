#include "quappo/gui/gui_tracker.hpp"

#include <QMessageBox>
#include <QSettings>
#include <QSignalBlocker>
#include <algorithm>

GuiTracker::GuiTracker(QWidget *parent) : QDialog(parent), ui(new Ui::GuiTracker) {
    ui->setupUi(this);
    init_connections();
    load_settings();
}

GuiTracker::~GuiTracker() {
    delete ui;
}

void GuiTracker::show_tracker_settings() {
    if (!isVisible()) {
        initial_config_ = current_settings();
    }
    show();
    raise();
    activateWindow();
}

void GuiTracker::reject() {
    apply_config(initial_config_);
    emit_current_settings();
    QDialog::reject();
}

double GuiTracker::unit_to_mm_factor(const QString &unit) {
    if (unit == "mm") {
        return 1.0;
    }
    if (unit == "cm") {
        return 10.0;
    }
    if (unit == "m") {
        return 1000.0;
    }
    if (unit == "km") {
        return 1000000.0;
    }
    return -1.0;
}

void GuiTracker::init_connections() {
    // --- Assignment Method ---
    connect(ui->assignment_method_combo, &QComboBox::currentIndexChanged, this, [this](int) { emit_current_settings(); });

    // --- Calibration ---
    connect(ui->calibration_reference_distance_spinbox, &QDoubleSpinBox::valueChanged, this, [this](double) {
        // Falls bereits kalibriert war, Skala mit neuer Referenzdistanz neu berechnen
        if (calibration_valid_ && calibration_pixel_distance_ > 0.0) {
            set_calibration_distance(calibration_pixel_distance_);
        } else {
            emit_current_settings();
        }
    });

    connect(ui->calibration_reference_unit_combo, &QComboBox::currentIndexChanged, this, [this](int) {
        if (calibration_valid_ && calibration_pixel_distance_ > 0.0) {
            set_calibration_distance(calibration_pixel_distance_);
        } else {
            emit_current_settings();
        }
    });

    connect(ui->calibration_draw_line_button, &QPushButton::clicked, this, &GuiTracker::calibration_line_requested);

    // --- Maximum Assignment Distance ---
    connect(ui->assignment_distance_spinbox, &QDoubleSpinBox::valueChanged, this, [this](double) { emit_current_settings(); });

    connect(ui->assignment_distance_unit_combo, &QComboBox::currentIndexChanged, this, [this](int index) {
        // Falls Einheit != px gewählt wird, aber noch nicht kalibriert ist -> Warnung & zurück auf px
        if (index != 0 && !calibration_valid_) {
            QMessageBox::information(this, "Calibration Required", "Please calibrate the distance first before using real-world units (mm/cm/m).");
            QSignalBlocker b(ui->assignment_distance_unit_combo);
            ui->assignment_distance_unit_combo->setCurrentIndex(0);
        }
        emit_current_settings();
    });

    connect(ui->line_tool_button, &QPushButton::clicked, this, &GuiTracker::line_tool_requested);

    // --- Recovery Management ---
    connect(ui->lost_object_recovery_checkbox, &QCheckBox::toggled, this, [this](bool) {
        update_recovery_controls();
        emit_current_settings();
    });

    connect(ui->lost_object_timeout_slider, &QSlider::valueChanged, this, [this](int value) {
        {
            QSignalBlocker b(ui->lost_object_timeout_spinbox);
            ui->lost_object_timeout_spinbox->setValue(value);
        }
        emit_current_settings();
    });

    connect(ui->lost_object_timeout_spinbox, &QSpinBox::valueChanged, this, [this](int value) {
        {
            QSignalBlocker b(ui->lost_object_timeout_slider);
            ui->lost_object_timeout_slider->setValue(value);
        }
        emit_current_settings();
    });

    // --- Action Buttons ---
    connect(ui->reset_settings_button, &QPushButton::clicked, this, &GuiTracker::reset_settings);

    connect(ui->save_button, &QPushButton::clicked, this, [this]() {
        save_settings();
        initial_config_ = current_settings();
        accept();
    });

    connect(ui->cancel_button, &QPushButton::clicked, this, &GuiTracker::reject);
}

void GuiTracker::apply_config(const TrackerConfig &c) {
    is_updating_ui_ = true;

    ui->assignment_method_combo->setCurrentIndex(c.assignment_method_);

    ui->calibration_reference_distance_spinbox->setValue(c.calibration_reference_distance_);
    ui->calibration_reference_unit_combo->setCurrentIndex(c.calibration_reference_unit_index_);
    calibration_pixel_distance_ = c.calibration_pixel_distance_;
    calibration_scale_ = c.calibration_scale_;
    calibration_valid_ = c.calibration_valid_;
    update_calibration_display();

    ui->assignment_distance_spinbox->setValue(c.assignment_distance_);
    ui->assignment_distance_unit_combo->setCurrentIndex(calibration_valid_ ? c.assignment_distance_unit_index_ : 0);

    ui->lost_object_recovery_checkbox->setChecked(c.lost_object_recovery_enabled_);
    ui->lost_object_timeout_slider->setValue(c.lost_object_timeout_frames_);
    ui->lost_object_timeout_spinbox->setValue(c.lost_object_timeout_frames_);
    update_recovery_controls();

    is_updating_ui_ = false;
}
void GuiTracker::update_recovery_controls() {
    const bool enabled = ui->lost_object_recovery_checkbox->isChecked();
    ui->lost_object_timeout_slider->setEnabled(enabled);
    ui->lost_object_timeout_spinbox->setEnabled(enabled);
}

void GuiTracker::set_calibration_distance(double pixel_distance) {
    if (pixel_distance <= 0.0) {
        return;
    }

    const double reference_distance = ui->calibration_reference_distance_spinbox->value();
    const QString unit = ui->calibration_reference_unit_combo->currentText();
    const double factor = unit_to_mm_factor(unit);

    if (reference_distance <= 0.0 || factor <= 0.0) {
        QMessageBox::warning(this, "Calibration", "Please enter a valid reference distance and unit.");
        return;
    }

    const double reference_distance_mm = reference_distance * factor;
    calibration_pixel_distance_ = pixel_distance;
    calibration_scale_ = reference_distance_mm / pixel_distance;
    calibration_valid_ = true;

    update_calibration_display();
    emit_current_settings();
}

void GuiTracker::set_measured_assignment_distance(double pixel_distance) {
    if (pixel_distance <= 0.0) {
        return;
    }

    is_updating_ui_ = true;
    ui->assignment_distance_unit_combo->setCurrentIndex(0); // px
    ui->assignment_distance_spinbox->setValue(pixel_distance);
    is_updating_ui_ = false;

    emit_current_settings();
}

double GuiTracker::convert_to_pixels(double distance, const QString &unit) const {
    if (unit == "px") {
        return distance;
    }
    if (!calibration_valid_ || calibration_scale_ <= 0.0) {
        return distance; // Fallback auf Pixelwert
    }

    const double factor = unit_to_mm_factor(unit);
    if (factor <= 0.0) {
        return distance;
    }

    const double distance_mm = distance * factor;
    return distance_mm / calibration_scale_;
}

void GuiTracker::update_calibration_display() {
    if (!calibration_valid_) {
        ui->calibration_status_label->setText("Status: Not calibrated");
        ui->calibration_measured_distance_value_label->setText("Not available");
        ui->calibration_scale_value_label->setText("Not available");
        return;
    }

    ui->calibration_status_label->setText("Status: Calibrated");
    ui->calibration_measured_distance_value_label->setText(QString::number(calibration_pixel_distance_, 'f', 2) + " px");
    ui->calibration_scale_value_label->setText(QString::number(calibration_scale_, 'f', 6) + " mm/px");
}

TrackerConfig GuiTracker::current_settings() const {
    TrackerConfig c;
    c.assignment_method_ = ui->assignment_method_combo->currentIndex();

    c.calibration_reference_distance_ = ui->calibration_reference_distance_spinbox->value();
    c.calibration_reference_unit_index_ = ui->calibration_reference_unit_combo->currentIndex();
    c.calibration_pixel_distance_ = calibration_pixel_distance_;
    c.calibration_scale_ = calibration_scale_;
    c.calibration_valid_ = calibration_valid_;

    c.assignment_distance_ = ui->assignment_distance_spinbox->value();
    c.assignment_distance_unit_index_ = ui->assignment_distance_unit_combo->currentIndex();
    c.assignment_distance_px_ = convert_to_pixels(c.assignment_distance_, ui->assignment_distance_unit_combo->currentText());

    c.lost_object_recovery_enabled_ = ui->lost_object_recovery_checkbox->isChecked();
    c.lost_object_timeout_frames_ = ui->lost_object_timeout_spinbox->value();

    return c;
}

void GuiTracker::emit_current_settings() {
    if (is_updating_ui_) {
        return;
    }
    emit settings_changed(current_settings());
}

void GuiTracker::save_settings() {
    QSettings settings("Quappo", "quappo");
    const TrackerConfig c = current_settings();

    settings.setValue("tracker/assignment_method", c.assignment_method_);
    settings.setValue("tracker/assignment_distance", c.assignment_distance_);
    settings.setValue("tracker/assignment_distance_unit", c.assignment_distance_unit_index_);

    settings.setValue("tracker/calibration_reference_distance", c.calibration_reference_distance_);
    settings.setValue("tracker/calibration_reference_unit", c.calibration_reference_unit_index_);
    settings.setValue("tracker/calibration_pixel_distance", c.calibration_pixel_distance_);
    settings.setValue("tracker/calibration_scale", c.calibration_scale_);
    settings.setValue("tracker/calibration_valid", c.calibration_valid_);

    settings.setValue("tracker/lost_object_recovery_enabled", c.lost_object_recovery_enabled_);
    settings.setValue("tracker/lost_object_timeout", c.lost_object_timeout_frames_);
    settings.sync();
}

void GuiTracker::load_settings() {
    QSettings settings("Quappo", "quappo");
    TrackerConfig c;

    c.assignment_method_ = settings.value("tracker/assignment_method", 0).toInt();
    c.assignment_distance_ = settings.value("tracker/assignment_distance", 50.0).toDouble();
    c.assignment_distance_unit_index_ = settings.value("tracker/assignment_distance_unit", 0).toInt();

    c.calibration_reference_distance_ = settings.value("tracker/calibration_reference_distance", 10.0).toDouble();
    c.calibration_reference_unit_index_ = settings.value("tracker/calibration_reference_unit", 1).toInt();
    c.calibration_pixel_distance_ = settings.value("tracker/calibration_pixel_distance", 0.0).toDouble();
    c.calibration_scale_ = settings.value("tracker/calibration_scale", 0.0).toDouble();
    c.calibration_valid_ = settings.value("tracker/calibration_valid", false).toBool();

    c.lost_object_recovery_enabled_ = settings.value("tracker/lost_object_recovery_enabled", true).toBool();
    c.lost_object_timeout_frames_ = settings.value("tracker/lost_object_timeout", 30).toInt();

    apply_config(c);
    initial_config_ = current_settings();
    emit_current_settings();
}

void GuiTracker::reset_settings() {
    apply_config(TrackerConfig{});
    emit_current_settings();
}

void GuiTracker::on_tracker_settings_requested() {
    emit_current_settings();
}
