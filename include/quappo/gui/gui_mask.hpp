#pragma once

#include <QDialog>

#include "quappo/mask/mask_config.hpp"
#include "ui_gui_mask.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class GuiMask;
}
QT_END_NAMESPACE

class GuiMask : public QDialog {
    Q_OBJECT

  public:
    explicit GuiMask(QWidget *parent = nullptr);
    ~GuiMask() override;

    void show_mask_settings();
    MaskConfig current_settings() const;

  public slots:
    void reject() override;
    void on_current_frame_changed(int value);
    void on_total_frames_changed(int value);
    void on_mask_settings_requested();

  signals:
    void settings_changed(const MaskConfig &config);
    void pipette_button_clicked();
    void seek_frame(int frame);

  private:
    Ui::GuiMask *ui;
    MaskConfig initial_config_;
    bool is_updating_ui_ = false;

    void init_range_sliders();
    void init_connections();
    void apply_config(const MaskConfig &c);
    void update_background_controls();
    void update_filter_controls();
    void emit_current_settings();

    void save_settings();
    void load_settings();
    void reset_settings();

    static int ensure_odd(int value, int min_val = 1, int max_val = 99);
};
