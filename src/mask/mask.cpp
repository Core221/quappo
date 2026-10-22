#include "quappo/mask/mask.hpp"

Mask::Mask(const MaskConfig& config, QObject* parent): 
    QObject(parent),
    config_(config)
{
}

void Mask::init()
{
    emit mask_settings_requested();
    emit mask_settings_changed(config_);
}

MaskConfig Mask::get_mask_config()
{
    return config_;
}

// SETTER
void Mask::on_hue_min_changed(int value)
{
    config_.hue_min_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_hue_max_changed(int value)
{
    config_.hue_max_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_saturation_min_changed(int value)
{
    config_.saturation_min_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_saturation_max_changed(int value)
{
    config_.saturation_max_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_value_min_changed(int value)
{
    config_.value_min_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_value_max_changed(int value)
{
    config_.value_max_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_median_filter_selected_changed(bool value)
{
    config_.median_filter_enabled_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_median_filter_value_changed(int value)
{
    config_.median_filter_size_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_gaussian_filter_selected_changed(bool value)
{
    config_.gaussian_filter_enabled_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_gaussian_filter_value_changed(int value)
{
    config_.gaussian_filter_size_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_opening_selected_changed(bool value)
{
    config_.opening_enabled_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_opening_value_changed(int value)
{
    config_.opening_size_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_closing_selected_changed(bool value)
{
    config_.closing_enabled_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_closing_value_changed(int value)
{
    config_.closing_size_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_size_selected_changed(bool value)
{
    config_.size_filter_enabled_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_size_height_value_changed(int value)
{
    config_.size_height_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_size_width_value_changed(int value)
{
    config_.size_width_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_size_tolerance_value_changed(int value)
{
    config_.size_tolerance_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_background_mode_changed(int mode)
{
    config_.background_mode_ = mode;
    emit mask_settings_changed(config_);
}

void Mask::on_background_image_value_changed(const std::string& value)
{
    config_.background_image_path_ = value;
    emit mask_settings_changed(config_);
}

void Mask::on_background_frame_value_changed(int value)
{
    config_.background_frame_ = value;
    emit mask_settings_changed(config_);
}