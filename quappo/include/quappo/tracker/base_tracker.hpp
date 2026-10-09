#pragma once

#include <vector>
#include <QString>
#include <opencv2/opencv.hpp>
#include <QPointF>
#include <QImage>
#include <QHash>

class BaseTracker
{
public:
    BaseTracker();

    QHash<QString, QPointF> track(std::vector<QString> sample_ids, cv::Mat binary_mask);
};

