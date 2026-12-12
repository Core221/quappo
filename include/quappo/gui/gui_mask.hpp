#pragma once

#include <QDebug>
#include <QDialog>
#include <QFileDialog>
#include <QSettings>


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
    ~GuiMask();
    void show_mask_settings();

  private:
    Ui::GuiMask *ui;

    void init_hsv_sliders();
    void connect_range_sliders();
    void emit_current_settings();

  signals:
    void hue_min_changed(int value);
    void hue_max_changed(int value);
    void saturation_min_changed(int value);
    void saturation_max_changed(int value);
    void value_min_changed(int value);
    void value_max_changed(int value);

    void median_filter_selected_changed(bool value);
    void median_filter_value_changed(int value);
    void gaussian_filter_selected_changed(bool value);
    void gaussian_filter_value_changed(int value);
    void opening_selected_changed(bool value);
    void opening_value_changed(int value);
    void closing_selected_changed(bool value);
    void closing_value_changed(int value);
    void size_selected_changed(bool value);
    void size_height_value_changed(int value);
    void size_width_value_changed(int value);
    void size_tolerance_value_changed(int value);

    void background_mode_changed(int mode);
    void background_image_value_changed(const std::string &value);
    void background_frame_value_changed(int value);

    void pipette_button_clicked();
    void rectangle_button_clicked();
    void seek_frame(int value);

  private:
    void saveSettings();
    void loadSettings();
    void resetSettings();

  private slots:
    void on_hue_min_edit_editingFinished();
    void on_hue_max_edit_editingFinished();
    void hue_min_slider_changed(int value);
    void hue_max_slider_changed(int value);
    void on_saturation_min_edit_editingFinished();
    void on_saturation_max_edit_editingFinished();
    void saturation_min_slider_changed(int value);
    void saturation_max_slider_changed(int value);
    void on_value_min_edit_editingFinished();
    void on_value_max_edit_editingFinished();
    void value_min_slider_changed(int value);
    void value_max_slider_changed(int value);
    void on_median_filter_checkbox_stateChanged(int state);
    void on_median_filter_slider_valueChanged(int value);
    void on_median_filter_size_edit_editingFinished();
    void on_gaussian_filter_checkbox_stateChanged(int state);
    void on_gaussian_filter_slider_valueChanged(int value);
    void on_gaussian_filter_size_edit_editingFinished();
    void on_opening_checkbox_stateChanged(int state);
    void on_opening_slider_valueChanged(int value);
    void on_opening_size_edit_editingFinished();
    void on_closing_checkbox_stateChanged(int state);
    void on_closing_slider_valueChanged(int value);
    void on_closing_size_edit_editingFinished();
    void on_size_checkbox_stateChanged(int state);
    void on_size_height_edit_editingFinished();
    void on_size_width_edit_editingFinished();
    void on_size_tolerance_slider_valueChanged(int value);
    void on_size_tolerance_edit_editingFinished();
    void on_video_slider_sliderReleased();
    void on_background_image_edit_editingFinished();
    void on_background_frame_edit_editingFinished();
    void on_pipette_button_clicked();
    void on_hsv_reset_button_clicked();
    void on_rectangle_button_clicked();
    void on_background_browse_button_clicked();
    void on_no_background_radio_button_clicked();
    void on_image_background_radio_button_clicked();
    void on_frame_background_radio_button_clicked();
    void on_ok_button_clicked();
    void on_reset_settings_button_clicked();

  public slots:
    void on_current_frame_changed(int value);
    void on_total_frames_changed(int value);
    void on_mask_settings_requested();
};
