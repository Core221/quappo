#include "quappo/mask/mask_creator.hpp"

MaskCreator::MaskCreator(const MaskConfig &config) : config_(config) {}

cv::Mat MaskCreator::process(const cv::Mat &frame) {
    if (frame.empty() || frame.type() != CV_8UC3) {
        return {};
    }

    // Process Pipeline
    cv::Mat mask = create_hsv_mask(frame);

    if (config_.median_filter_enabled_) {
        apply_median_filter(mask);
    }
    if (config_.gaussian_filter_enabled_) {
        apply_gaussian_filter(mask);
    }
    if (config_.opening_enabled_) {
        apply_opening(mask);
    }
    if (config_.closing_enabled_) {
        apply_closing(mask);
    }
    if (config_.size_filter_enabled_) {
        apply_size_filter(mask);
    }
    if (config_.background_mode_ != 0) {
        subtract_background(mask);
    }
    return mask;
}

cv::Mat MaskCreator::create_hsv_mask(const cv::Mat &image) {
    cv::Mat hsv;
    cv::cvtColor(image, hsv, cv::COLOR_BGR2HSV);
    cv::Mat mask;
    cv::inRange(hsv, cv::Scalar(config_.hue_min_, config_.saturation_min_, config_.value_min_),
                cv::Scalar(config_.hue_max_, config_.saturation_max_, config_.value_max_), mask);
    return mask;
}

void MaskCreator::apply_median_filter(cv::Mat &image) {
    int size = std::max(1, config_.median_filter_size_);
    if (size % 2 == 0) {
        ++size;
    }
    cv::medianBlur(image, image, size);
}

void MaskCreator::apply_gaussian_filter(cv::Mat &image) {
    int size = std::max(1, config_.gaussian_filter_size_);
    if (size % 2 == 0) {
        size++;
    }
    cv::GaussianBlur(image, image, cv::Size(size, size), 0);
    cv::threshold(image, image, 127, 255, cv::THRESH_BINARY);
}

void MaskCreator::apply_opening(cv::Mat &image) {
    int size = std::max(1, config_.opening_size_);
    if (size % 2 == 0) {
        size++;
    }
    const cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(size, size));
    cv::morphologyEx(image, image, cv::MORPH_OPEN, kernel);
}

void MaskCreator::apply_closing(cv::Mat &image) {
    int size = std::max(1, config_.closing_size_);
    if (size % 2 == 0) {
        size++;
    }
    const cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(size, size));
    cv::morphologyEx(image, image, cv::MORPH_CLOSE, kernel);
}

void MaskCreator::apply_size_filter(cv::Mat &image) {}

void MaskCreator::subtract_background(cv::Mat &image) {}

void MaskCreator::set_config(const MaskConfig &config) {
    config_ = config;
}

const MaskConfig &MaskCreator::get_config() {
    return config_;
}