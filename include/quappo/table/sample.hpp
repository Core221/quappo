#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <opencv2/opencv.hpp>

class Sample
{
public:
    Sample();
    Sample(const std::string& id);
    Sample(const std::string& id, std::size_t size);

    void add_coordinate(int frame, const cv::Point2f& coordinate);
    void add_coordinate(int frame, const cv::Point2f& coordinate, bool manually_set);
    void add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates);
    void add_coordinates(const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates, const std::vector<bool>& manually_set);

    void remove_coordinate(int frame);
    void remove_coordinates(const std::vector<int>& frames);

    std::vector<cv::Point2f> get_coordinates() const;
    const cv::Point2f& get_coordinate(int frame) const;
    std::vector<cv::Point2f> get_coordinates(const std::vector<int>& frames) const;

    void set_manually(int frame, bool state);
    bool get_manually_set(int frame) const;
    std::vector<bool> get_manually_set(const std::vector<int>& frames) const;

    void set_id(const std::string& id);
    const std::string& get_id() const;

    void set_size(std::size_t size);
    std::size_t size() const;

    std::size_t get_missing_coordinates() const;

        


private:
    std::string id_;
    std::vector<cv::Point2f> coordinates_;
    std::vector<bool> manually_set_;
    size_t missing_coordinates_;
};
