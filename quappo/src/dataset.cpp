#include "quappo/dataset.hpp"
#include <iostream>

Dataset::Dataset()
{
}

Dataset::Dataset(const QString& video_path): video_path_(video_path)
{
}

const QString& Dataset::get_video_path() const
{
    return video_path_;
}

void Dataset::set_video_path(const QString& video_path)
{
    video_path_ = video_path;
}

const std::vector<Coordinate>& Dataset::coordinates() const
{
    return coordinates_;
}

std::size_t Dataset::size() const
{
    return coordinates_.size();
}

const Coordinate& Dataset::get_coordinate(std::size_t index) const
{
    return coordinates_.at(index);
}

void Dataset::add_coordinate(const Coordinate& coordinate)
{
    coordinates_.push_back(coordinate);
}

void Dataset::set_coordinate(std::size_t index, const Coordinate& coordinate)
{
    coordinates_.at(index) = coordinate;
}

void Dataset::remove_coordinate(std::size_t index)
{
    coordinates_.erase(coordinates_.begin() + index);
}

void Dataset::clear()
{
    coordinates_.clear();
}

const std::vector<QString>& Dataset::get_sample_ids() const
{
    return sample_ids_;
}
const QString Dataset::get_sample_id(int index) const
{
    return sample_ids_.at(index);
}


void Dataset::set_sample_ids(const std::vector<QString>& ids)
{
    sample_ids_ = ids;
}

void Dataset::set_sample_id(const QString& id, const int& index)
{
    sample_ids_.at(index) = id;
}
