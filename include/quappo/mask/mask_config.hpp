#pragma once
#include <string>

struct MaskConfig {
    int hue_min_ = 0;
    int hue_max_ = 179;

    int saturation_min_ = 0;
    int saturation_max_ = 255;

    int value_min_ = 0;
    int value_max_ = 255;

    bool median_filter_enabled_ = false;
    int median_filter_size_ = 3;

    bool gaussian_filter_enabled_ = false;
    int gaussian_filter_size_ = 3;

    bool opening_enabled_ = false;
    int opening_size_ = 3;

    bool closing_enabled_ = false;
    int closing_size_ = 3;

    bool size_filter_enabled_ = false;
    int size_width_ = 0;
    int size_height_ = 0;
    int size_tolerance_ = 0;

    int background_mode_ = 0;
    std::string background_image_path_;
    int background_frame_ = 0;
};
