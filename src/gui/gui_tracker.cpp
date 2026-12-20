
#include "quappo/gui/gui_tracker.hpp"

#include <QMessageBox>
#include <QSettings>
#include <QtGlobal>

GuiTracker::GuiTracker(QWidget *parent) : QDialog(parent), ui(new Ui::GuiTracker) {

    ui->setupUi(this);

    init_slider_range();
    load_settings();
}

GuiTracker::~GuiTracker() {
    delete ui;
}

// ============================================================
// Initialization
// ============================================================

void GuiTracker::init_slider_range() {
    ui->lost_object_timeout_slider->setRange(1, 300);
}

void GuiTracker::show_tracker_settings() {
    if (isVisible()) {
        raise();
        activateWindow();
        return;
    }

    show();
    raise();
    activateWindow();
}

// ============================================================
// Settings
// ============================================================

void GuiTracker::save_settings() {
    QSettings settings("Quappo", "quappo");

    // Assignment
    settings.setValue("tracker/assignment_method", ui->assignment_method_combo->currentIndex());
    settings.setValue("tracker/assignment_distance", ui->assignment_distance_edit->text());
    settings.setValue("tracker/assignment_distance_unit", ui->assignment_distance_unit_combo->currentIndex());

    // Calibration
    settings.setValue("tracker/calibration_reference_distance", ui->calibration_reference_distance_edit->text());
    settings.setValue("tracker/calibration_reference_unit", ui->calibration_reference_unit_combo->currentIndex());
    settings.setValue("tracker/calibration_pixel_distance", calibration_pixel_distance);
    settings.setValue("tracker/calibration_scale", calibration_scale);
    settings.setValue("tracker/calibration_valid", calibration_valid);

    // Recovery Management
    settings.setValue("tracker/lost_object_recovery_enabled", ui->lost_object_recovery_checkbox->isChecked());
    settings.setValue("tracker/lost_object_timeout", ui->lost_object_timeout_slider->value());
    settings.sync();

    close();
}

void GuiTracker::load_settings() {
    QSettings settings("Quappo", "quappo");

    // Assignment
    ui->assignment_method_combo->setCurrentIndex(settings.value("tracker/assignment_method", 0).toInt());
    ui->assignment_distance_edit->setText(settings.value("tracker/assignment_distance", "50").toString());
    ui->assignment_distance_unit_combo->setCurrentIndex(settings.value("tracker/assignment_distance_unit", 0).toInt());

    // Calibration
    ui->calibration_reference_distance_edit->setText(settings.value("tracker/calibration_reference_distance", "10").toString());
    ui->calibration_reference_unit_combo->setCurrentIndex(settings.value("tracker/calibration_reference_unit", 1).toInt());
    calibration_pixel_distance = settings.value("tracker/calibration_pixel_distance", 0.0).toDouble();
    calibration_scale = settings.value("tracker/calibration_scale", 0.0).toDouble();
    calibration_valid = settings.value("tracker/calibration_valid", false).toBool();

    update_calibration_display();

    // Recovery Management
    ui->lost_object_recovery_checkbox->setChecked(settings.value("tracker/lost_object_recovery_enabled", true).toBool());
    ui->lost_object_timeout_slider->setValue(settings.value("tracker/lost_object_timeout", 30).toInt());

    // Update dependent widgets
    ui->lost_object_timeout_edit->setText(QString::number(ui->lost_object_timeout_slider->value()));
    ui->lost_object_timeout_slider->setEnabled(ui->lost_object_recovery_checkbox->isChecked());
    ui->lost_object_timeout_edit->setEnabled(ui->lost_object_recovery_checkbox->isChecked());
}

void GuiTracker::reset_settings() {
    // Assignment
    ui->assignment_method_combo->setCurrentIndex(0);
    ui->assignment_distance_edit->setText("50");
    ui->assignment_distance_unit_combo->setCurrentIndex(0);

    // Calibration
    ui->calibration_reference_distance_edit->setText("10");
    ui->calibration_reference_unit_combo->setCurrentIndex(1);

    calibration_pixel_distance = 0.0;
    calibration_scale = 0.0;
    calibration_valid = false;

    update_calibration_display();

    // Recovery Management
    ui->lost_object_recovery_checkbox->setChecked(true);
    ui->lost_object_timeout_slider->setValue(30);

    ui->lost_object_timeout_edit->setText(QString::number(ui->lost_object_timeout_slider->value()));

    ui->lost_object_timeout_slider->setEnabled(true);
    ui->lost_object_timeout_edit->setEnabled(true);
}

// ============================================================
// Assignment Settings
// ============================================================

void GuiTracker::on_assignment_method_combo_currentIndexChanged(int index) {
    switch (index) {
    case 0:
        // Nearest Neighbor
        break;

    case 1:
        // Hungarian Algorithm
        break;

    default:
        break;
    }
}

void GuiTracker::on_assignment_distance_edit_textChanged(const QString &text) {
    bool ok = false;
    double value = text.toDouble(&ok);

    if (!ok || value < 0)
        return;

    update_assignment_distance();
}

void GuiTracker::on_assignment_distance_unit_combo_currentIndexChanged(int index) {
    Q_UNUSED(index);
    update_assignment_distance();
}

void GuiTracker::update_assignment_distance() {
    bool ok = false;

    double distance = ui->assignment_distance_edit->text().toDouble(&ok);

    if (!ok || distance < 0)
        return;

    if (calibration_valid) {
        double distance_px = convert_to_pixels(distance, ui->assignment_distance_unit_combo->currentText());

        Q_UNUSED(distance_px);
    }
}

// ============================================================
// Distance Calibration
// ============================================================

void GuiTracker::on_calibration_reference_distance_edit_textChanged(const QString &text) {

    Q_UNUSED(text);
}

void GuiTracker::on_calibration_reference_unit_combo_currentIndexChanged(int index) {

    Q_UNUSED(index);
}

void GuiTracker::on_calibration_draw_line_button_clicked() {
    // Start line drawing in the video/image view.
    // The resulting pixel distance must be passed to
    // set_calibration_distance().
}

void GuiTracker::set_calibration_distance(double pixel_distance) {
    if (pixel_distance <= 0) {
        return;
    }

    bool ok = false;
    double reference_distance = ui->calibration_reference_distance_edit->text().toDouble(&ok);

    if (!ok || reference_distance <= 0) {
        QMessageBox::warning(this, "Calibration", "Please enter a valid reference distance.");
        return;
    }

    QString unit = ui->calibration_reference_unit_combo->currentText();
    double reference_distance_mm = reference_distance;

    if (unit == "cm") {
        reference_distance_mm *= 10.0;
    } else if (unit == "m") {
        reference_distance_mm *= 1000.0;
    } else if (unit == "km") {
        reference_distance_mm *= 1000000.0;
    } else {
        throw std::invalid_argument("Unsupported distance unit: " + unit.toStdString());
    }
    calibration_pixel_distance = pixel_distance;

    // Millimeters per pixel
    calibration_scale = reference_distance_mm / pixel_distance;
    calibration_valid = true;

    update_calibration_display();
}

double GuiTracker::convert_to_pixels(double distance, const QString &unit) const {
    if (!calibration_valid || calibration_scale <= 0)
        return -1.0;

    double distance_mm = distance;

    if (unit == "cm")
        distance_mm *= 10.0;
    else if (unit == "m")
        distance_mm *= 1000.0;
    else if (unit == "km")
        distance_mm *= 1000000.0;

    return distance_mm / calibration_scale;
}

void GuiTracker::update_calibration_display() {
    if (!calibration_valid) {
        ui->calibration_status_label->setText("Status: Not calibrated");
        ui->calibration_measured_distance_value_label->setText("Not available");
        ui->calibration_scale_value_label->setText("Not available");
        return;
    }

    ui->calibration_status_label->setText("Status: Calibrated");

    ui->calibration_measured_distance_value_label->setText(QString::number(calibration_pixel_distance, 'f', 2) + " px");

    ui->calibration_scale_value_label->setText(QString::number(calibration_scale, 'f', 6) + " mm/px");
}

// ============================================================
// Line Tool
// ============================================================

void GuiTracker::on_line_tool_button_clicked() {
    // Activate line tool for measuring distances in the image.
}

// ============================================================
// Recovery Management
// ============================================================

void GuiTracker::on_lost_object_recovery_checkbox_toggled(bool checked) {
    ui->lost_object_timeout_slider->setEnabled(checked);
    ui->lost_object_timeout_edit->setEnabled(checked);
}

void GuiTracker::on_lost_object_timeout_slider_valueChanged(int value) {
    ui->lost_object_timeout_edit->setText(QString::number(value));
}

void GuiTracker::on_lost_object_timeout_edit_textChanged(const QString &text) {
    bool ok = false;

    int value = text.toInt(&ok);

    if (ok) {
        value = qBound(ui->lost_object_timeout_slider->minimum(), value, ui->lost_object_timeout_slider->maximum());

        ui->lost_object_timeout_slider->setValue(value);
    }
}

// ============================================================
// Dialog Buttons
// ============================================================

void GuiTracker::on_ok_button_clicked() {
    save_settings();
    accept();
}

void GuiTracker::on_reset_settings_button_clicked() {
    reset_settings();
}
