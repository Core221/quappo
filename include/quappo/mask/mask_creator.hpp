#pragma once

#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>

#include "quappo/mask/mask_config.hpp"

class MaskCreator {
  public:
    explicit MaskCreator(const MaskConfig &config);
    cv::Mat process(const cv::Mat &frame);
    void set_config(const MaskConfig &config);
    const MaskConfig &get_config();

  private:
    MaskConfig config_;

    cv::Mat create_hsv_mask(const cv::Mat &image);

    void apply_median_filter(cv::Mat &image);
    void apply_gaussian_filter(cv::Mat &image);
    void apply_opening(cv::Mat &image);
    void apply_closing(cv::Mat &image);
    void apply_size_filter(cv::Mat &image);
    void subtract_background(cv::Mat &image);
};