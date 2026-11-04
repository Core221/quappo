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
    if (frame >= static_cast<int>(coordinates_.size()))
    {
        coordinates_.resize(frame + 1);
        
    }
    if (!(std::isnan(coordinate.x) || std::isnan(coordinate.y)) && missing_coordinates_ > 0){
        missing_coordinates_--;
    }
    if (std::isnan(coordinate.x) || std::isnan(coordinate.y)){
        missing_coordinates_++;
    }
    if(frame >= static_cast<int>(manually_set_.size())){
        manually_set_.resize(frame +1);
    } 
    coordinates_[frame] = coordinate;
    manually_set_[frame] = manually_set;
}

void Sample::add_coordinate(int frame, const cv::Point2f& coordinate)
{
    if (frame >= static_cast<int>(coordinates_.size()))
    {
        coordinates_.resize(frame + 1);
    }

    if (!(std::isnan(coordinate.x) || std::isnan(coordinate.y)) && missing_coordinates_ > 0){
        missing_coordinates_--;
    }
    if (std::isnan(coordinate.x) && std::isnan(coordinate.y)){
        missing_coordinates_++;
    }

    if(frame >= static_cast<int>(manually_set_.size())){
        manually_set_.resize(frame +1);
        manually_set_[frame] = false;
    } 
    coordinates_[frame] = coordinate;
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates)
{
    for (size_t i = 0; i < frames.size(); i++)
    {
        add_coordinate(frames[i], coordinates[i]);
    }
}

void Sample::add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates, const std::vector<bool>& manually_set)
{
    for (size_t i = 0; i < frames.size(); i++)
    {
        add_coordinate(frames[i], coordinates[i], manually_set[i]);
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
    manually_set_.resize(size);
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

    manually_set_[frame] = state;
}

std::size_t Sample::get_missing_coordinates() const
{
    return missing_coordinates_;
}