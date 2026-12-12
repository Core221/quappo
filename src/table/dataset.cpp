
#include "quappo/table/dataset.hpp"

// ============================================================
// Constructors
// ============================================================

Dataset::Dataset() = default;

Dataset::Dataset(const std::string &id) : id_(id) {}

Dataset::Dataset(std::size_t size) {
    resize(size);
}

Dataset::Dataset(const std::string &id, std::size_t size) : id_(id) {
    resize(size);
}

// ============================================================
// Identification
// ============================================================

const std::string &Dataset::id() const {
    return id_;
}

void Dataset::set_id(const std::string &id) {
    id_ = id;
}

// ============================================================
// Size and status
// ============================================================

std::size_t Dataset::sample_count() const {
    return samples_.size();
}

std::size_t Dataset::frame_count() const {
    return times_.size();
}

bool Dataset::empty() const {
    return samples_.empty();
}

void Dataset::resize(std::size_t frame_count) {
    times_.resize(frame_count, std::numeric_limits<double>::quiet_NaN());

    for (Sample &sample : samples_) {
        sample.resize(frame_count);
    }
}

void Dataset::clear() {
    samples_.clear();
    times_.clear();
}

std::size_t Dataset::missing_count() const {
    std::size_t count = 0;

    for (const Sample &sample : samples_) {
        count += sample.missing_count();
    }

    return count;
}

// ============================================================
// Sample access
// ============================================================

Sample *Dataset::sample(const std::string &id) {
    const std::size_t index = sample_index(id);

    if (index == std::numeric_limits<std::size_t>::max()) {
        return nullptr;
    }

    return &samples_[index];
}

const Sample *Dataset::sample(const std::string &id) const {
    const std::size_t index = sample_index(id);

    if (index == std::numeric_limits<std::size_t>::max()) {
        return nullptr;
    }

    return &samples_[index];
}

Sample &Dataset::sample(std::size_t index) {
    return samples_.at(index);
}

const Sample &Dataset::sample(std::size_t index) const {
    return samples_.at(index);
}

const std::vector<Sample> &Dataset::samples() const {
    return samples_;
}

std::vector<std::string> Dataset::sample_ids() const {
    std::vector<std::string> result;
    result.reserve(samples_.size());

    for (const Sample &sample : samples_) {
        result.push_back(sample.id());
    }

    return result;
}

bool Dataset::contains_sample(const std::string &id) const {
    return sample_index(id) != std::numeric_limits<std::size_t>::max();
}

std::size_t Dataset::sample_index(const std::string &id) const {
    for (std::size_t i = 0; i < samples_.size(); ++i) {
        if (samples_[i].id() == id) {
            return i;
        }
    }

    return std::numeric_limits<std::size_t>::max();
}

// ============================================================
// Sample modification
// ============================================================

void Dataset::add_sample(const std::string &id) {
    if (contains_sample(id)) {
        return;
    }

    samples_.emplace_back(id, frame_count());
}

void Dataset::insert_sample(const std::string &id, std::size_t index) {
    if (contains_sample(id)) {
        return;
    }

    if (index > samples_.size()) {
        throw std::out_of_range("Sample index out of range");
    }

    samples_.emplace(samples_.begin() + static_cast<std::ptrdiff_t>(index), id, frame_count());
}

void Dataset::remove_sample(const std::string &id) {
    auto it = std::find_if(samples_.begin(), samples_.end(),
                           [&id](const Sample &current) { return current.id() == id; });

    if (it != samples_.end()) {
        samples_.erase(it);
    }
}

void Dataset::remove_sample(std::size_t index) {
    if (index >= samples_.size()) {
        throw std::out_of_range("Sample index out of range");
    }

    samples_.erase(samples_.begin() + index);
}

void Dataset::set_sample_ids(const std::vector<std::string> &ids) {
    std::vector<Sample> new_samples;
    new_samples.reserve(ids.size());

    for (const std::string &id : ids) {
        const auto duplicate =
            std::find_if(new_samples.begin(), new_samples.end(),
                         [&id](const Sample &current) { return current.id() == id; });

        if (duplicate != new_samples.end()) {
            continue;
        }

        new_samples.emplace_back(id, frame_count());
    }

    samples_ = std::move(new_samples);
}

// ============================================================
// Coordinate access
// ============================================================

std::map<std::string, cv::Point2f> Dataset::coordinate(int frame) const {
    std::map<std::string, cv::Point2f> result;

    for (const Sample &current : samples_) {
        result.emplace(current.id(), current.coordinate(frame));
    }

    return result;
}

std::map<std::string, std::vector<cv::Point2f>>
Dataset::coordinates(const std::vector<int> &frames) const {
    std::map<std::string, std::vector<cv::Point2f>> result;

    for (const Sample &current : samples_) {
        result.emplace(current.id(), current.coordinates(frames));
    }

    return result;
}

std::vector<cv::Point2f> Dataset::coordinate_points(const std::vector<int> &frames) const {
    std::vector<cv::Point2f> result;
    result.reserve(samples_.size() * frames.size());

    for (int frame : frames) {
        if (frame < 0 || static_cast<std::size_t>(frame) >= frame_count()) {
            throw std::out_of_range("Frame index out of range");
        }
    }

    for (const Sample &current : samples_) {
        const auto &data = current.data();

        for (int frame : frames) {
            result.push_back(data[static_cast<std::size_t>(frame)].position);
        }
    }

    return result;
}

cv::Point2f Dataset::coordinate(const std::string &sample_id, int frame) const {
    const Sample *current = sample(sample_id);

    if (current == nullptr) {
        throw std::out_of_range("Sample does not exist");
    }

    return current->coordinate(frame);
}

std::vector<cv::Point2f> Dataset::coordinates(const std::string &sample_id,
                                              const std::vector<int> &frames) const {
    const Sample *current = sample(sample_id);

    if (current == nullptr) {
        throw std::out_of_range("Sample does not exist");
    }

    return current->coordinates(frames);
}

// ============================================================
// Coordinate modification
// ============================================================

bool Dataset::set_coordinate(const std::string &sample_id, int frame, const cv::Point2f &coordinate,
                             bool write_protected) {
    Sample *current = sample(sample_id);

    if (current == nullptr) {
        samples_.emplace_back(sample_id, frame_count());
        current = &samples_.back();
    }

    if (frame >= 0 && static_cast<std::size_t>(frame) >= frame_count()) {
        resize(static_cast<std::size_t>(frame) + 1);
    }

    return current->set_coordinate(frame, coordinate, write_protected);
}

void Dataset::set_coordinates(const std::string &sample_id, const std::vector<int> &frames,
                              const std::vector<cv::Point2f> &coordinates) {
    Sample *current = sample(sample_id);

    if (current == nullptr) {
        add_sample(sample_id);
        current = &samples_.back();
    }

    current->set_coordinates(frames, coordinates);
}

void Dataset::set_coordinates(const std::string &sample_id, const std::vector<int> &frames,
                              const std::vector<cv::Point2f> &coordinates,
                              const std::vector<bool> &write_protected) {
    Sample *current = sample(sample_id);

    if (current == nullptr) {
        add_sample(sample_id);
        current = &samples_.back();
    }

    current->set_coordinates(frames, coordinates, write_protected);
}

// Set coordinates for multiple samples

void Dataset::set_coordinate(const std::map<std::string, cv::Point2f> &coordinates, int frame,
                             bool write_protected) {
    for (const auto &pair : coordinates) {
        set_coordinate(pair.first, frame, pair.second, write_protected);
    }
}

void Dataset::set_coordinates(const std::map<std::string, std::vector<cv::Point2f>> &coordinates,
                              const std::vector<int> &frames) {
    for (const auto &pair : coordinates) {
        set_coordinates(pair.first, frames, pair.second);
    }
}

void Dataset::set_coordinates(const std::map<std::string, std::vector<cv::Point2f>> &coordinates,
                              const std::vector<int> &frames,
                              const std::vector<bool> &write_protected) {
    for (const auto &pair : coordinates) {
        set_coordinates(pair.first, frames, pair.second, write_protected);
    }
}

// ============================================================
// Coordinate removal
// ============================================================

void Dataset::remove_coordinate(const std::string &sample_id, int frame) {
    Sample *current = sample(sample_id);

    if (current != nullptr) {
        current->remove_coordinate(frame);
    }
}

void Dataset::remove_coordinates(const std::string &sample_id, const std::vector<int> &frames) {
    Sample *current = sample(sample_id);

    if (current != nullptr) {
        current->remove_coordinates(frames);
    }
}

void Dataset::remove_coordinate(int frame) {
    for (Sample &current : samples_) {
        current.remove_coordinate(frame);
    }
}

void Dataset::remove_coordinates(const std::vector<int> &frames) {
    for (Sample &current : samples_) {
        current.remove_coordinates(frames);
    }
}

void Dataset::clear_coordinates() {
    for (Sample &current : samples_) {
        current.clear_coordinates();
    }
}

void Dataset::clear_coordinates(const std::string &sample_id) {
    Sample *current = sample(sample_id);

    if (current != nullptr) {
        current->clear_coordinates();
    }
}

// ============================================================
// Time access
// ============================================================

double Dataset::time(int frame) const {
    if (frame < 0 || static_cast<std::size_t>(frame) >= times_.size()) {
        return std::numeric_limits<double>::quiet_NaN();
    }

    return times_[static_cast<std::size_t>(frame)];
}

const std::vector<double> &Dataset::times() const {
    return times_;
}

void Dataset::set_time(int frame, double time) {
    if (frame < 0) {
        throw std::out_of_range("Frame index cannot be negative");
    }

    const std::size_t index = static_cast<std::size_t>(frame);

    if (index >= frame_count()) {
        resize(index + 1);
    }

    times_[index] = time;
}

void Dataset::set_times(const std::vector<double> &times) {
    resize(times.size());
    times_ = times;
}