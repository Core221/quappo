
#pragma once

#include <QDebug>
#include <QDialog>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QString>

#include "ui_gui_tracker.h"

QT_BEGIN_NAMESPACE

namespace Ui {
class GuiTracker;
}

QT_END_NAMESPACE

class GuiTracker : public QDialog {
    Q_OBJECT

  public:
    explicit GuiTracker(QWidget *parent = nullptr);
    ~GuiTracker();

    void show_tracker_settings();

    // Calibration
    void set_calibration_distance(double pixel_distance);

  private:
    Ui::GuiTracker *ui;

    // Calibration data
    double calibration_pixel_distance = 0.0;
    double calibration_scale = 0.0;
    bool calibration_valid = false;

    // Initialization
    void init_slider_range();

    // Settings
    void save_settings();
    void load_settings();
    void reset_settings();

    // Calibration helpers
    void update_calibration_display();
    void update_assignment_distance();

    double convert_to_pixels(double distance, const QString &unit) const;

  private slots:

    // Assignment Settings
    void on_assignment_method_combo_currentIndexChanged(int index);
    void on_assignment_distance_edit_textChanged(const QString &text);
    void on_assignment_distance_unit_combo_currentIndexChanged(int index);
    void on_line_tool_button_clicked();

    // Distance Calibration
    void on_calibration_reference_distance_edit_textChanged(const QString &text);
    void on_calibration_reference_unit_combo_currentIndexChanged(int index);
    void on_calibration_draw_line_button_clicked();

    // Recovery Management
    void on_lost_object_recovery_checkbox_toggled(bool checked);
    void on_lost_object_timeout_slider_valueChanged(int value);
    void on_lost_object_timeout_edit_textChanged(const QString &text);

    // Dialog Buttons
    void on_ok_button_clicked();
    void on_reset_settings_button_clicked();

  public slots:
};
