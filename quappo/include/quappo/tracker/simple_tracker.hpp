#pragma once

#include <vector>
#include <QString>
#include <opencv2/opencv.hpp>
#include <QPointF>
#include <QImage>

#include "quappo/tracker/base_tracker.hpp"
#include "quappo/mask_creator.hpp"
#include "quappo/mask_config.hpp"
#include "quappo/dataset.hpp"

class SimpleTracker : public BaseTracker
{
public:
    explicit SimpleTracker();
    explicit SimpleTracker(const MaskConfig& config);

    QHash<QString, QPointF> track(const cv::Mat& video_frame, size_t current_position, const Dataset& dataset) override;

private:
    MaskCreator mask_creator_;
    std::vector<cv::Mat> frames_;

    std::vector<cv::Point2f> last_position_;
    bool first_frame_;

    std::vector<cv::Point2f> get_initial_object_position(size_t N, const std::vector<std::vector<cv::Point>>& contours);
    QHash<QString, QPointF> coordinates_to_hash(const std::vector<QString> sample_ids, const std::vector<cv::Point2f>& coordinates);
    std::vector<cv::Point2f> closest_proximity(const std::vector<std::vector<cv::Point>>& contours);
};