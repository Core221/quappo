#pragma once

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <opencv2/core.hpp>

#include "quappo/table/dataset.hpp"

class BaseTracker
{
public:
    virtual ~BaseTracker() = default;
    virtual std::map<std::string, cv::Point2f> track(const cv::Mat& video_frame, size_t current_position, const Dataset& dataset) = 0;
};