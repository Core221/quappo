#include "quappo/sample.hpp"

Sample::Sample()
{
}

Sample::Sample(const QString& id): 
    id_(id)
{
}

Sample::Sample(const QString& id, std::size_t size): 
    id_(id),
    coordinates_(size)
{
}

void Sample::add_coordinate(int frame, const QPointF& coordinate)
{
    if (frame >= static_cast<int>(coordinates_.size()))
    {
        coordinates_.resize(frame + 1);
    }

    coordinates_[frame] = coordinate;
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates)
{
    for (size_t i = 0; i < frames.size(); i++)
    {
        add_coordinate(frames[i], coordinates[i]);
    }
}

const QPointF& Sample::get_coordinate(int frame) const
{
    return coordinates_.at(frame);
}

std::vector<QPointF> Sample::get_coordinates(const std::vector<int>& frames) const
{
    std::vector<QPointF> result;
    for (int frame : frames)
    {
        result.push_back(coordinates_.at(frame));
    }
    return result;
}

void Sample::set_id(const QString& id)
{
    id_ = id;
}

const QString& Sample::get_id() const
{
    return id_;
}

void Sample::set_size(std::size_t size)
{
    coordinates_.resize(size);
}

std::size_t Sample::size() const
{
    return coordinates_.size();
}
