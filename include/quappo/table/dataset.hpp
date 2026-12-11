#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <opencv2/opencv.hpp>

#include <QFile>
#include <QTextStream>
#include <algorithm>
#include <limits>

#include "quappo/table/sample.hpp"

class Dataset
{
public:
    Dataset();
    Dataset(const std::string& id);
    Dataset(std::size_t size);
    Dataset(const std::string& id, std::size_t size);

    void set_id(const std::string& id);
    const std::string& get_id() const;

    void set_size(std::size_t size);
    std::size_t size() const;

    std::size_t count_missing_coordinates() const;

    std::map<std::string, cv::Point2f> get_coordinate(int frame) const;
    std::map<std::string, std::vector<cv::Point2f>> get_coordinates(const std::vector<int>& frames) const;
    std::vector<cv::Point2f> get_coordinate_points(const std::vector<int>& frames) const;

    cv::Point2f get_coordinate_from_sample(const std::string& id, int frame) const;
    std::vector<cv::Point2f> get_coordinates_from_sample(const std::string& id, const std::vector<int>& frames) const;

    void add_coordinate(const std::string& id, int frame, const cv::Point2f& coordinates);
    void add_coordinate(const std::string& id, int frame, const cv::Point2f& coordinates, bool manually_set);
    void add_coordinates(const std::string& id, const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates);
    void add_coordinates(const std::string& id, const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates, const std::vector<bool>& manually_set);
    
    void add_coordinate(const std::map<std::string, cv::Point2f>& coordinates, int frame);
    void add_coordinate(const std::map<std::string, cv::Point2f>& coordinates, int frame, bool manually_set);
    void add_coordinate(const std::map<std::string, std::vector<cv::Point2f>>& coordinates, const std::vector<int>& frames);
    void add_coordinate(const std::map<std::string, std::vector<cv::Point2f>>& coordinates, const std::vector<int>& frames, const std::vector<bool>& manually_set);

    void remove_coordinate(const std::string& id, int frame);
    void remove_coordinates(const std::string& id, const std::vector<int>& frames);

    void remove_coordinate(int frame);
    void remove_coordinates(const std::vector<int>& frames);

    Sample* get_sample(const std::string& id);
    const std::vector<Sample>& get_samples() const;
    std::vector<Sample>& get_samples();
    void add_sample(const std::string& id);
    void add_sample(const std::string& id, int index);

    void remove_sample(const std::string& id);
    void remove_sample(int index);

    bool sample_id_exist(const std::string& id) const;
    std::vector<std::string> get_sample_ids();
    const std::vector<std::string> get_sample_ids() const;
    void set_sample_ids(std::vector<std::string> sample_ids);

    void add_time(int frame, double time);
    double get_time(int frame) const;

    const std::vector<double>& get_times() const;
    std::vector<double>& get_times();
    
private:
    std::vector<Sample> samples_;
    std::vector<double> times_;
    std::string id_;
};
