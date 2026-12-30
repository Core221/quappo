#pragma once

#include <QDialog>
#include <QString>

#include "quappo/tracker/tracker_config.hpp"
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
    ~GuiTracker() override;

    void show_tracker_settings();
    TrackerConfig current_settings() const;

    // Calibration & Line Tool Rückgabewerte vom VideoPlayer
    void set_calibration_distance(double pixel_distance);
    void set_measured_assignment_distance(double pixel_distance);

  public slots:
    void reject() override;
    void on_tracker_settings_requested();

  signals:
    void settings_changed(const TrackerConfig &config);
    void calibration_line_requested();
    void line_tool_requested();

  private:
    Ui::GuiTracker *ui;

    double calibration_pixel_distance_ = 0.0;
    double calibration_scale_ = 0.0;
    bool calibration_valid_ = false;

    TrackerConfig initial_config_;
    bool is_updating_ui_ = false;

    void init_connections();
    void apply_config(const TrackerConfig &c);
    void emit_current_settings();

    void save_settings();
    void load_settings();
    void reset_settings();

    void update_calibration_display();
    void update_recovery_controls();

    double convert_to_pixels(double distance, const QString &unit) const;
    static double unit_to_mm_factor(const QString &unit);
};
