#include "quappo/table/sample.hpp"


Sample::Sample():
    missing_coordinates_(0)
{
}

Sample::Sample(const std::string& id): 
    id_(id),
    missing_coordinates_(0)
{
}

Sample::Sample(const std::string& id, std::size_t size): 
    id_(id),
    missing_coordinates_(0)
{
    set_size(size);
}


void Sample::add_coordinate(int frame, const cv::Point2f& coordinate, bool manually_set)
{
    if (frame < 0) {
        throw std::out_of_range("Frame index cannot be negative");
    }
    
    if (frame >= static_cast<int>(coordinates_.size())) {   //resize if necessary
        set_size(static_cast<std::size_t>(frame + 1));
    }

    const auto is_missing = [](const cv::Point2f& point) {
        return std::isnan(point.x) || std::isnan(point.y);
    };

    const bool was_missing = is_missing(coordinates_[frame]);
    const bool now_missing = is_missing(coordinate);

    if (was_missing && !now_missing) {
        missing_coordinates_--;
    }
    else if (!was_missing && now_missing) {
        missing_coordinates_++;
    }

    if(manually_set_[frame]){
        return;
    }
    coordinates_[frame] = coordinate;
    manually_set_[frame] = manually_set;
}

void Sample::add_coordinate(int frame, const cv::Point2f& coordinate)
{
    add_coordinate(frame, coordinate, false);   
}


void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates)
{
    if (frames.size() != coordinates.size())
    {
        throw std::invalid_argument( "Frames and coordinates must have equal sizes.");
    }
    for (int frame : frames)
    {
        if (frame < 0)
        {
            throw std::out_of_range("Negative frame index");
        }
    }

    for (size_t i = 0; i < frames.size(); ++i)
    {
        add_coordinate(frames[i], coordinates[i]);
    }
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates, const std::vector<bool>& manually_set)
{
    if (frames.size() != coordinates.size() || frames.size() != manually_set.size())
    {
        throw std::invalid_argument( "Frames, coordinates and manually_set must have equal sizes.");
    }
    for (int frame : frames)
    {
        if (frame < 0)
        {
            throw std::out_of_range("Negative frame index");
        }
    }

    for (size_t i = 0; i < frames.size(); ++i)
    {
        add_coordinate(frames[i], coordinates[i], manually_set[i]);
    }
}

void Sample::remove_coordinate(int frame)
{
    if (frame < 0 || static_cast<std::size_t>(frame) >= coordinates_.size())
    {
        throw std::out_of_range("Frame index out of range");
    }

    const bool was_missing = std::isnan(coordinates_[frame].x) || std::isnan(coordinates_[frame].y);

    if (!was_missing)
    {
        missing_coordinates_++;
    }

    coordinates_[frame] = cv::Point2f(std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::quiet_NaN());

    manually_set_[frame] = false;
}


void Sample::remove_coordinates(const std::vector<int>& frames)
{
    for (int frame : frames)
    {
        if (frame < 0 || static_cast<std::size_t>(frame) >= coordinates_.size())
        {
            throw std::out_of_range("Frame index out of range");
        }
    }

    for (int frame : frames)
    {
        remove_coordinate(frame);
    }
}


std::vector<cv::Point2f> Sample::get_coordinates() const
{
    return coordinates_;
}

const cv::Point2f& Sample::get_coordinate(int frame) const
{
    return coordinates_.at(frame);
}

std::vector<cv::Point2f> Sample::get_coordinates(const std::vector<int>& frames) const
{
    std::vector<cv::Point2f> result;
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

void Sample::set_id(const std::string& id)
{
    id_ = id;
}

const std::string& Sample::get_id() const
{
    return id_;
}

void Sample::set_size(std::size_t size)
{
    coordinates_.resize(size, cv::Point2f(std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::quiet_NaN()));
    manually_set_.resize(size, false);
    missing_coordinates_ = 0;
    for (const cv::Point2f& coordinate : coordinates_)
    {
        if(std::isnan(coordinate.x) || std::isnan(coordinate.y)){
            missing_coordinates_++;
        }
    }
}

std::size_t Sample::size() const
{
    return coordinates_.size();
}

void Sample::set_manually(int frame, bool state)
{
    if (frame < 0 || static_cast<std::size_t>(frame) >= manually_set_.size()) {
        throw std::out_of_range("Frame index out of range");
    }

    manually_set_[frame] = state;
}

std::size_t Sample::get_missing_coordinates() const
{
    return missing_coordinates_;
}