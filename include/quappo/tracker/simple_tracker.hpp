#pragma once

#include <iostream>
#include <map>
#include <opencv2/core.hpp>
#include <opencv2/geometry/2d.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>


#include "quappo/mask/mask_config.hpp"
#include "quappo/mask/mask_creator.hpp"
#include "quappo/table/dataset.hpp"
#include "quappo/tracker/base_tracker.hpp"


class SimpleTracker : public BaseTracker {
  public:
    explicit SimpleTracker();
    explicit SimpleTracker(const MaskConfig &config);

    std::map<std::string, cv::Point2f> track(const cv::Mat &video_frame, size_t current_position,
                                             const Dataset &dataset) override;
    void set_config(const MaskConfig &config);
    void set_first_frame(bool first_frame);

  private:
    MaskCreator mask_creator_;
    std::vector<cv::Mat> frames_;

    std::vector<cv::Point2f> last_positions_;
    bool first_frame_;

    std::vector<cv::Point2f>
    get_initial_object_position(size_t N, const std::vector<std::vector<cv::Point>> &contours);
    std::vector<cv::Point2f> closest_proximity(size_t N,
                                               const std::vector<std::vector<cv::Point>> &contours);
};