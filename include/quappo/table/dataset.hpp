
#pragma once

#include <algorithm>
#include <limits>
#include <map>
#include <opencv2/opencv.hpp>
#include <stdexcept>
#include <string>
#include <vector>

#include "quappo/table/sample.hpp"

class Dataset {
  public:
    // ========================================================
    // Constructors
    // ========================================================

    Dataset();
    explicit Dataset(const std::string &id);
    explicit Dataset(std::size_t size);
    Dataset(const std::string &id, std::size_t size);

    // ========================================================
    // Identification
    // ========================================================

    const std::string &id() const;
    void set_id(const std::string &id);

    // ========================================================
    // Size and status
    // ========================================================

    std::size_t frame_count() const;
    std::size_t sample_count() const;
    bool empty() const;

    void resize(std::size_t size);
    void clear();

    std::size_t missing_count() const;

    // ========================================================
    // Sample access
    // ========================================================

    Sample *sample(const std::string &id);
    const Sample *sample(const std::string &id) const;

    Sample &sample(std::size_t index);
    const Sample &sample(std::size_t index) const;

    const std::vector<Sample> &samples() const;

    std::vector<std::string> sample_ids() const;
    bool contains_sample(const std::string &id) const;

    std::size_t sample_index(const std::string &id) const;

    // ========================================================
    // Sample modification
    // ========================================================

    void add_sample(const std::string &id);
    void insert_sample(const std::string &id, std::size_t index);

    void remove_sample(const std::string &id);
    void remove_sample(std::size_t index);

    void set_sample_ids(const std::vector<std::string> &ids);

    // ========================================================
    // Coordinate access
    // ========================================================

    std::map<std::string, cv::Point2f> coordinate(int frame) const;
    std::map<std::string, std::vector<cv::Point2f>>
    coordinates(const std::vector<int> &frames) const;

    std::vector<cv::Point2f> coordinate_points(const std::vector<int> &frames) const;
    cv::Point2f coordinate(const std::string &sample_id, int frame) const;
    std::vector<cv::Point2f> coordinates(const std::string &sample_id,
                                         const std::vector<int> &frames) const;

    // ========================================================
    // Coordinate modification
    // ========================================================

    bool set_coordinate(const std::string &sample_id, int frame, const cv::Point2f &coordinate,
                        bool write_protected = false);
    void set_coordinates(const std::string &sample_id, const std::vector<int> &frames,
                         const std::vector<cv::Point2f> &coordinates);
    void set_coordinates(const std::string &sample_id, const std::vector<int> &frames,
                         const std::vector<cv::Point2f> &coordinates,
                         const std::vector<bool> &write_protected);

    // Set coordinates for multiple samples
    void set_coordinate(const std::map<std::string, cv::Point2f> &coordinates, int frame,
                        bool write_protected = false);
    void set_coordinates(const std::map<std::string, std::vector<cv::Point2f>> &coordinates,
                         const std::vector<int> &frames);
    void set_coordinates(const std::map<std::string, std::vector<cv::Point2f>> &coordinates,
                         const std::vector<int> &frames, const std::vector<bool> &write_protected);

    // ========================================================
    // Coordinate removal
    // ========================================================

    void remove_coordinate(const std::string &sample_id, int frame);
    void remove_coordinates(const std::string &sample_id, const std::vector<int> &frames);

    void remove_coordinate(int frame);
    void remove_coordinates(const std::vector<int> &frames);

    void clear_coordinates();
    void clear_coordinates(const std::string &sample_id);

    // ========================================================
    // Time access
    // ========================================================

    double time(int frame) const;
    const std::vector<double> &times() const;

    void set_time(int frame, double time);
    void set_times(const std::vector<double> &times);

  private:
    std::vector<Sample> samples_;
    std::vector<double> times_;
    std::string id_;
};
