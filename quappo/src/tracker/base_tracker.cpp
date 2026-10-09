#include "quappo/tracker/base_tracker.hpp"
#include <random>

BaseTracker::BaseTracker()
{

}


QHash<QString, QPointF> BaseTracker::track(std::vector<QString> sample_ids, cv::Mat binary_mask)
{
    QHash<QString, QPointF> coordinates;

    for (const QString& sample_id : sample_ids)
    {
        coordinates.insert(sample_id , QPointF(2, 22));
    }
    return coordinates;
}
