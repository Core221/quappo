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

void Mask::init(){
    emit mask_settings_requested();
}


QImage Mask::process_image(const QImage& image)
{
    //Transform to Mat for processing steps in OpenCV
    cv::Mat input(image.height(), image.width(), CV_8UC3, const_cast<uchar*>(image.constBits()), image.bytesPerLine());

    //Process Pipeline
    cv::Mat mask = create_hsv_mask(input);

    if (median_filter_enabled_){
        apply_median_filter(mask);
    }
    if (gaussian_filter_enabled_){
        apply_gaussian_filter(mask);
    }
    if (opening_enabled_){
        apply_opening(mask);
    }
    if (closing_enabled_){
        apply_closing(mask);
    }   
    if (size_filter_enabled_){
        apply_size_filter(mask);
    }
    if (background_mode_ != BackgroundMode::None){
        subtract_background(mask);
    }
        
    //Transform back to QImage
    QImage result(mask.cols, mask.rows, QImage::Format_Grayscale8);
    std::memcpy(result.bits(), mask.data, mask.total());

    return result;
}

cv::Mat Mask::create_hsv_mask(const cv::Mat& image)
{
    cv::Mat hsv;
    cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);
    cv::Mat mask;
    cv::inRange(hsv, cv::Scalar(hue_min_, saturation_min_, value_min_), cv::Scalar(hue_max_, saturation_max_, value_max_), mask);
    return mask;
}

void Mask::apply_median_filter(cv::Mat& image)
{
    int size = std::max(1, median_filter_size_);
    if (size % 2 == 0){
        ++size;
    }
    cv::medianBlur(image, image, size);
}

void Mask::apply_gaussian_filter(cv::Mat& image)
{
    int size = std::max(1, gaussian_filter_size_);
    if (size % 2 == 0){
        size++;
    }
    cv::GaussianBlur(image, image, cv::Size(size, size), 0);
    cv::threshold(image, image, 127, 255, cv::THRESH_BINARY);
}

void Mask::apply_opening(cv::Mat& image)
{
    int size = std::max(1, opening_size_);
    if (size % 2 == 0){
        size++;
    }
    const cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(size, size));
    cv::morphologyEx(image, image, cv::MORPH_OPEN, kernel);
}

void Mask::apply_closing(cv::Mat& image)
{
    int size = std::max(1, closing_size_);
    if (size % 2 == 0){
        size++;
    }
    const cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(size, size));
    cv::morphologyEx(image, image, cv::MORPH_CLOSE, kernel);
}

void Mask::apply_size_filter(cv::Mat& image)
{
}


void Mask::subtract_background(cv::Mat& image)
{
}


//SETTER

void Mask::on_tracker_requests_mask(const QImage& image)
{
    emit mask_to_tracker(process_image(image));
    
}

void Mask::on_video_player_requests_mask(const QImage& image)
{
    emit mask_to_video_player(process_image(image));
}

void Mask::on_hue_min_changed(int value)
{
    hue_min_ = value;
    emit mask_settings_changed();
}

void Mask::on_hue_max_changed(int value)
{
    hue_max_ = value;
    emit mask_settings_changed();
}

void Mask::on_saturation_min_changed(int value)
{
    saturation_min_ = value;
    emit mask_settings_changed();
}

void Mask::on_saturation_max_changed(int value)
{
    saturation_max_ = value;
    emit mask_settings_changed();
}

void Mask::on_value_min_changed(int value)
{
    value_min_ = value;
    emit mask_settings_changed();
}

void Mask::on_value_max_changed(int value)
{
    value_max_ = value;
    emit mask_settings_changed();
}

void Mask::on_median_filter_selected_changed(bool value)
{
    median_filter_enabled_ = value;
    emit mask_settings_changed();
}

void Mask::on_median_filter_value_changed(int value)
{
    median_filter_size_ = value;
    emit mask_settings_changed();
}

void Mask::on_gaussian_filter_selected_changed(bool value)
{
    gaussian_filter_enabled_ = value;
    emit mask_settings_changed();
}

void Mask::on_gaussian_filter_value_changed(int value)
{
    gaussian_filter_size_ = value;
    emit mask_settings_changed();
}

void Mask::on_opening_selected_changed(bool value)
{
    opening_enabled_ = value;
    emit mask_settings_changed();
}

void Mask::on_opening_value_changed(int value)
{
    opening_size_ = value;
    emit mask_settings_changed();
}

void Mask::on_closing_selected_changed(bool value)
{
    closing_enabled_ = value;
    emit mask_settings_changed();
}

void Mask::on_closing_value_changed(int value)
{
    closing_size_ = value;
    emit mask_settings_changed();
}

void Mask::on_size_selected_changed(bool value)
{
    size_filter_enabled_ = value;
    emit mask_settings_changed();
}

void Mask::on_size_height_value_changed(int value)
{
    size_height_ = value;
    emit mask_settings_changed();
}

void Mask::on_size_width_value_changed(int value)
{
    size_width_ = value;
    emit mask_settings_changed();
}

void Mask::on_size_tolerance_value_changed(int value)
{
    size_tolerance_ = value;
    emit mask_settings_changed();
}

void Mask::on_background_mode_changed(int mode)
{
    background_mode_ = static_cast<BackgroundMode>(mode);
    emit mask_settings_changed();
}

void Mask::on_background_image_value_changed(const QString& value)
{
    background_image_path_ = value;
    emit mask_settings_changed();
}

void Mask::on_background_frame_value_changed(int value)
{
    background_frame_ = value;
    emit mask_settings_changed();
}



