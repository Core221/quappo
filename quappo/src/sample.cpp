#include "quappo/sample.hpp"

#include <iostream>

Sample::Sample()
{
}

Sample::Sample(const QString& id): 
    id_(id)
{
}

Sample::Sample(const QString& id, std::size_t size): 
    id_(id),
    coordinates_(size),
    manually_set_(size)
{
}

void Sample::add_coordinate(int frame, const QPointF& coordinate, bool manually_set)
{
    if (frame >= static_cast<int>(coordinates_.size()))
    {
        coordinates_.resize(frame + 1);
        
    }
    if(frame >= static_cast<int>(manually_set_.size())){
        manually_set_.resize(frame +1);
    } 
    coordinates_[frame] = coordinate;
    manually_set_[frame] = manually_set;
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates)
{
    for (size_t i = 0; i < frames.size(); i++)
    {
        add_coordinate(frames[i], coordinates[i], false);
    }
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates, const std::vector<bool>& manually_set)
{
    for (size_t i = 0; i < frames.size(); i++)
    {
        add_coordinate(frames[i], coordinates[i], manually_set[i]);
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

bool Sample::get_manually_set(int frame) const
{
    if (frame >= 0 && static_cast<size_t>(frame) < manually_set_.size())
    {
        return manually_set_.at(frame);
    }
    return false;
}

std::vector<bool> Sample::get_manually_set(const std::vector<int>& frames) const
{
    std::vector<bool> result;
    for (int frame : frames)
    {
        result.push_back(manually_set_.at(frame));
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
    manually_set_.resize(size);
}

std::size_t Sample::size() const
{
    return coordinates_.size();
}

void Sample::set_manually(int frame, bool state)
{

    manually_set_[frame] = state;
}
