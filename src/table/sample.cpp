#include "quappo/table/sample.hpp"

// ============================================================
// Constructors
// ============================================================

Sample::Sample() = default;

Sample::Sample(const std::string &id) : id_(id) {}

Sample::Sample(const std::string &id, std::size_t size) : id_(id) {
    resize(size);
}

// ============================================================
// Identification
// ============================================================

const std::string &Sample::id() const {
    return id_;
}

void Sample::set_id(const std::string &id) {
    id_ = id;
}

// ============================================================
// Size
// ============================================================

std::size_t Sample::size() const {
    return coordinates_.size();
}

bool Sample::empty() const {
    return coordinates_.empty();
}

void Sample::resize(std::size_t size) {
    const float nan = std::numeric_limits<float>::quiet_NaN();

    coordinates_.resize(size, Coordinate{cv::Point2f(nan, nan), false});

    missing_coordinates_ = 0;

    for (const Coordinate &coordinate : coordinates_) {
        if (coordinate.is_missing()) {
            ++missing_coordinates_;
        }
    }
}

void Sample::clear() {
    coordinates_.clear();
    missing_coordinates_ = 0;
}

// ============================================================
// Coordinate access
// ============================================================

const cv::Point2f &Sample::coordinate(int frame) const {
    check_frame(frame);

    return coordinates_[static_cast<std::size_t>(frame)].position;
}

const Coordinate &Sample::data(int frame) const {
    check_frame(frame);

    return coordinates_[static_cast<std::size_t>(frame)];
}

std::vector<cv::Point2f> Sample::coordinates() const {
    std::vector<cv::Point2f> result;
    result.reserve(coordinates_.size());

    for (const Coordinate &coordinate : coordinates_) {
        result.push_back(coordinate.position);
    }

    return result;
}

std::vector<cv::Point2f> Sample::coordinates(const std::vector<int> &frames) const {
    std::vector<cv::Point2f> result;
    result.reserve(frames.size());

    for (int frame : frames) {
        check_frame(frame);

        result.push_back(coordinates_[static_cast<std::size_t>(frame)].position);
    }

    return result;
}

const std::vector<Coordinate> &Sample::data() const {
    return coordinates_;
}

// ============================================================
// Single coordinate modification
// ============================================================

bool Sample::set_coordinate(int frame, const cv::Point2f &coordinate, bool write_protected) {
    if (frame < 0) {
        throw std::out_of_range("Frame index cannot be negative");
    }

    const std::size_t index = static_cast<std::size_t>(frame);

    if (index >= coordinates_.size()) {
        resize(index + 1);
    }

    Coordinate &current = coordinates_[index];

    if (current.write_protected) {
        return false;
    }

    const bool was_missing = current.is_missing();

    const bool now_missing = std::isnan(coordinate.x) || std::isnan(coordinate.y);

    if (was_missing && !now_missing) {
        missing_coordinates_--;
    } else if (!was_missing && now_missing) {
        missing_coordinates_++;
    }

    current.position = coordinate;
    current.write_protected = write_protected;

    return true;
}

void Sample::remove_coordinate(int frame) {
    check_frame(frame);

    Coordinate &current = coordinates_[static_cast<std::size_t>(frame)];

    if (!current.is_missing()) {
        missing_coordinates_++;
    }

    current.reset();
}

// ============================================================
// Multiple coordinate modification
// ============================================================

void Sample::set_coordinates(const std::vector<int> &frames,
                             const std::vector<cv::Point2f> &coordinates) {
    if (frames.size() != coordinates.size()) {
        throw std::invalid_argument("Frames and coordinates must have equal sizes.");
    }

    for (int frame : frames) {
        if (frame < 0) {
            throw std::out_of_range("Negative frame index");
        }
    }

    for (std::size_t i = 0; i < frames.size(); ++i) {
        set_coordinate(frames[i], coordinates[i]);
    }
}

void Sample::set_coordinates(const std::vector<int> &frames,
                             const std::vector<cv::Point2f> &coordinates,
                             const std::vector<bool> &write_protected) {
    if (frames.size() != coordinates.size() || frames.size() != write_protected.size()) {
        throw std::invalid_argument(
            "Frames, coordinates and write_protected must have equal sizes.");
    }

    for (int frame : frames) {
        if (frame < 0) {
            throw std::out_of_range("Negative frame index");
        }
    }

    for (std::size_t i = 0; i < frames.size(); ++i) {
        set_coordinate(frames[i], coordinates[i], write_protected[i]);
    }
}

void Sample::remove_coordinates(const std::vector<int> &frames) {
    for (int frame : frames) {
        check_frame(frame);
    }

    for (int frame : frames) {
        remove_coordinate(frame);
    }
}

void Sample::clear_coordinates() {
    const float nan = std::numeric_limits<float>::quiet_NaN();

    for (Coordinate &coordinate : coordinates_) {
        coordinate.position = cv::Point2f(nan, nan);
        coordinate.write_protected = false;
    }

    missing_coordinates_ = coordinates_.size();
}

// ============================================================
// Write protection
// ============================================================

bool Sample::is_write_protected(int frame) const {
    if (frame < 0 || static_cast<std::size_t>(frame) >= coordinates_.size()) {
        return false;
    }

    return coordinates_[static_cast<std::size_t>(frame)].write_protected;
}

void Sample::set_write_protected(int frame, bool state) {
    check_frame(frame);

    coordinates_[static_cast<std::size_t>(frame)].write_protected = state;
}

void Sample::set_write_protected(const std::vector<int> &frames, bool state) {
    for (int frame : frames) {
        check_frame(frame);
    }

    for (int frame : frames) {
        coordinates_[static_cast<std::size_t>(frame)].write_protected = state;
    }
}

// ============================================================
// Missing coordinates
// ============================================================

bool Sample::is_missing(int frame) const {
    check_frame(frame);

    return coordinates_[static_cast<std::size_t>(frame)].is_missing();
}

std::size_t Sample::missing_count() const {
    return missing_coordinates_;
}

// ============================================================
// Internal helpers
// ============================================================

void Sample::check_frame(int frame) const {
    if (frame < 0 || static_cast<std::size_t>(frame) >= coordinates_.size()) {
        throw std::out_of_range("Frame index out of range");
    }
}
