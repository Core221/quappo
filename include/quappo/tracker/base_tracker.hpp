#pragma once

#include <vector>
#include <QString>
#include <QPointF>
#include <QHash>
#include <opencv2/core.hpp>
#include "quappo/dataset.hpp"

class BaseTracker
{
public:
    virtual ~BaseTracker() = default;
    virtual QHash<QString, QPointF> track(const cv::Mat& video_frame, size_t current_position, const Dataset& dataset) = 0;
};