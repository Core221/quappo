#include "quappo/mask.hpp"
#include <iostream>

Mask::Mask(QObject* parent): 
    QObject(parent),
    hue_min_(0),
    hue_max_(180),
    saturation_min_(0),
    saturation_max_(255),
    value_min_(0),
    value_max_(255),
    median_filter_enabled_(false),
    median_filter_size_(3),
    gaussian_filter_enabled_(false),
    gaussian_filter_size_(3),
    opening_enabled_(false),
    opening_size_(3),
    closing_enabled_(false),
    closing_size_(3),
    size_filter_enabled_(false),
    size_width_(0),
    size_height_(0),
    size_tolerance_(0),
    background_mode_(BackgroundMode::None),
    background_image_path_(QString()),
    background_frame_(0)
{
}

Mask::~Mask()
{
}

void Mask::on_video_path_changed(const QString& text)
{
}

void Mask::on_hue_min_changed(int value)
{
}

void Mask::on_hue_max_changed(int value)
{
}

void Mask::on_saturation_min_changed(int value)
{
}

void Mask::on_saturation_max_changed(int value)
{
}

void Mask::on_value_min_changed(int value)
{
}

void Mask::on_value_max_changed(int value)
{
}

void Mask::on_median_filter_selected_changed(bool value)
{
}

void Mask::on_median_filter_value_changed(int value)
{
}

void Mask::on_gaussian_filter_selected_changed(bool value)
{
}

void Mask::on_gaussian_filter_value_changed(int value)
{
}

void Mask::on_opening_selected_changed(bool value)
{
}

void Mask::on_opening_value_changed(int value)
{
}

void Mask::on_closing_selected_changed(bool value)
{
}

void Mask::on_closing_value_changed(int value)
{
}

void Mask::on_size_selected_changed(bool value)
{
}

void Mask::on_size_height_value_changed(int value)
{
}

void Mask::on_size_width_value_changed(int value)
{
}

void Mask::on_size_tolerance_value_changed(int value)
{
}

void Mask::on_background_mode_changed(int mode)
{
}

void Mask::on_background_image_value_changed(const QString& value)
{
}

void Mask::on_background_frame_value_changed(int value)
{
}

void Mask::on_tracker_requests_mask(const QImage& image)
{
}

void Mask::on_video_player_requests_mask(const QImage& image)
{
}
