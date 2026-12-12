
#pragma once

#include <cmath>
#include <limits>
#include <opencv2/opencv.hpp>
#include <stdexcept>
#include <string>
#include <vector>

struct Coordinate {
    cv::Point2f position;
    bool write_protected = false;

    bool is_missing() const {
        return std::isnan(position.x) || std::isnan(position.y);
    }

    void reset() {
        const float nan = std::numeric_limits<float>::quiet_NaN();
        position = cv::Point2f(nan, nan);
        write_protected = false;
    }
};

class Sample {
  public:
    // Constructors
    Sample();
    explicit Sample(const std::string &id);
    Sample(const std::string &id, std::size_t size);

    // Identification
    const std::string &id() const;
    void set_id(const std::string &id);

    // Size
    std::size_t size() const;
    bool empty() const;
    void resize(std::size_t size);
    void clear();

    // Single coordinate access
    const cv::Point2f &coordinate(int frame) const;
    const Coordinate &data(int frame) const;

    // Multiple coordinate access
    std::vector<cv::Point2f> coordinates() const;
    std::vector<cv::Point2f> coordinates(const std::vector<int> &frames) const;

    // Direct read-only access
    const std::vector<Coordinate> &data() const;

    // Single coordinate modification
    bool set_coordinate(int frame, const cv::Point2f &coordinate, bool write_protected = false);

    void remove_coordinate(int frame);

    // Multiple coordinate modification
    void set_coordinates(const std::vector<int> &frames,
                         const std::vector<cv::Point2f> &coordinates);

    void set_coordinates(const std::vector<int> &frames,
                         const std::vector<cv::Point2f> &coordinates,
                         const std::vector<bool> &write_protected);

    void remove_coordinates(const std::vector<int> &frames);
    void clear_coordinates();

    // Write protection
    bool is_write_protected(int frame) const;
    void set_write_protected(int frame, bool state);

    void set_write_protected(const std::vector<int> &frames, bool state);

    // Missing coordinates
    bool is_missing(int frame) const;
    std::size_t missing_count() const;

  private:
    std::string id_;
    std::vector<Coordinate> coordinates_;

    std::size_t missing_coordinates_ = 0;

    // Internal helpers
    void check_frame(int frame) const;
};
