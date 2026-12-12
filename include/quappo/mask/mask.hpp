#pragma once

#include <iostream>
#include <opencv2/core.hpp>
#include <string>


#include <QObject>

#include "quappo/mask/mask_config.hpp"

class Mask : public QObject {
    Q_OBJECT

  public:
    explicit Mask(const MaskConfig &config, QObject *parent = nullptr);
    void init();
    MaskConfig get_mask_config();

  signals:
    void mask_to_video_player(const cv::Mat &image);
    void mask_settings_changed(const MaskConfig &config);
    void mask_settings_requested();

  public slots:

    void on_hue_min_changed(int value);
    void on_hue_max_changed(int value);
    void on_saturation_min_changed(int value);
    void on_saturation_max_changed(int value);
    void on_value_min_changed(int value);
    void on_value_max_changed(int value);
    void on_median_filter_selected_changed(bool value);
    void on_median_filter_value_changed(int value);
    void on_gaussian_filter_selected_changed(bool value);
    void on_gaussian_filter_value_changed(int value);
    void on_opening_selected_changed(bool value);
    void on_opening_value_changed(int value);
    void on_closing_selected_changed(bool value);
    void on_closing_value_changed(int value);
    void on_size_selected_changed(bool value);
    void on_size_height_value_changed(int value);
    void on_size_width_value_changed(int value);
    void on_size_tolerance_value_changed(int value);
    void on_background_mode_changed(int mode);
    void on_background_image_value_changed(const std::string &value);
    void on_background_frame_value_changed(int value);

  private:
    MaskConfig config_;
};
