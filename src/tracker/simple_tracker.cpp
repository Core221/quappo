#include "quappo/tracker/simple_tracker.hpp"

SimpleTracker::SimpleTracker() : SimpleTracker(MaskConfig{}) {}

SimpleTracker::SimpleTracker(const MaskConfig &config)
    : BaseTracker(), mask_creator_(config), first_frame_(true) {}

std::map<std::string, cv::Point2f>
SimpleTracker::track(const cv::Mat &video_frame, size_t current_position, const Dataset &dataset) {
    // Get tracking object count
    const std::vector<Sample> &samples = dataset.samples();

    if (samples.empty() || video_frame.empty()) {
        return {};
    }

    // Create binary mask from frame
    cv::Mat mask = mask_creator_.process(video_frame);

    // Find contours
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    std::vector<cv::Point2f> new_positions;
    // Get the initial tracking objects
    if (first_frame_) {
        // Get biggest Objects from left to right
        new_positions = get_initial_object_position(samples.size(), contours);
        first_frame_ = false;
    } else {
        // Map new objects to closest objects from last position
        new_positions = closest_proximity(samples.size(), contours);
    }
    if (last_positions_.empty()) {
        last_positions_ = new_positions;
    }

    // Don't overwrite points set by the user
    std::map<std::string, cv::Point2f> result;
    for (size_t i = 0; i < samples.size(); i++) {
        if (samples[i].is_write_protected(current_position)) {
            cv::Point2f manual_position = samples[i].coordinate(current_position);
            result[samples[i].id()] = manual_position;
            last_positions_[i] = manual_position;
            continue;
        }

        result[samples[i].id()] = new_positions[i];
        if (!(std::isnan(new_positions[i].x) || std::isnan(new_positions[i].y))) {
            last_positions_[i] = new_positions[i];
        }
    }

    return result;
}

std::vector<cv::Point2f>
SimpleTracker::get_initial_object_position(size_t N,
                                           const std::vector<std::vector<cv::Point>> &contours) {
    // init coordinates with NaN as default
    std::vector<cv::Point2f> coordinates(N, cv::Point2f(std::numeric_limits<float>::quiet_NaN(),
                                                        std::numeric_limits<float>::quiet_NaN()));

    if (contours.empty()) {
        return coordinates;
    }

    // Get N biggest contours
    std::vector<std::vector<cv::Point>> sorted = contours;

    std::sort(sorted.begin(), sorted.end(),
              [](const auto &a, const auto &b) { return cv::contourArea(a) > cv::contourArea(b); });

    if (sorted.size() > N) {
        sorted.resize(N);
    }
    std::sort(sorted.begin(), sorted.end(), [](const auto &a, const auto &b) {
        return cv::boundingRect(a).x < cv::boundingRect(b).x;
    });

    // Assign contours from left to right to sample_ids
    for (size_t i = 0; i < sorted.size(); i++) {
        const cv::Moments m = cv::moments(sorted[i]);
        if (m.m00 != 0) {
            coordinates[i] =
                cv::Point2f(static_cast<float>(m.m10 / m.m00), static_cast<float>(m.m01 / m.m00));
        }
    }
    return coordinates;
}

std::vector<cv::Point2f>
SimpleTracker::closest_proximity(size_t N, const std::vector<std::vector<cv::Point>> &contours) {
    bool recovery_needed = false;
    std::vector<cv::Point2f> coordinates(N, cv::Point2f(std::numeric_limits<float>::quiet_NaN(),
                                                        std::numeric_limits<float>::quiet_NaN()));

    if (contours.empty()) { // Case no contours found -> all NaN
        return coordinates;
    }

    if (contours.size() <
        N) { // Case less contours than objects -> map contour to closest object, rest = NaN
        for (const std::vector<cv::Point> &contour : contours) {
            const cv::Moments m = cv::moments(contour);
            if (m.m00 == 0) {
                continue;
            }
            cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);
            float smallest_distance = std::numeric_limits<float>::infinity();
            size_t index = last_positions_.size();
            for (size_t i = 0; i < last_positions_.size(); i++) {
                if (!(std::isnan(coordinates[i].x) ||
                      std::isnan(coordinates[i].y))) { // skip already assigned objects
                    continue;
                }
                if ((std::isnan(last_positions_[i].x) ||
                     std::isnan(last_positions_[i].y))) { // skip objects that were not found before
                    continue;
                }

                float distance = cv::norm(center - last_positions_[i]);
                if (distance < smallest_distance) {
                    smallest_distance = distance;
                    index = i;
                }
            }
            if (index == last_positions_.size()) {
                continue;
            }
            coordinates[index] = center;
        }
        return coordinates;
    }

    // Case: more or same amount of contours to objects
    // Compute center of contours once for efficiency
    std::vector<cv::Point2f> centers;
    centers.reserve(contours.size());
    for (const auto &contour : contours) {
        const cv::Moments m = cv::moments(contour);
        if (m.m00 != 0) {
            centers.emplace_back(static_cast<float>(m.m10 / m.m00),
                                 static_cast<float>(m.m01 / m.m00));
        }
    }

    // Map object to its closest contour -> double mapping possible
    for (size_t i = 0; i < N; i++) {
        float smallest_distance = std::numeric_limits<float>::infinity();
        cv::Point2f closest_position(std::numeric_limits<float>::quiet_NaN(),
                                     std::numeric_limits<float>::quiet_NaN());

        if (std::isnan(last_positions_[i].x) ||
            std::isnan(last_positions_[i].y)) { // skip objects that were not found before
            recovery_needed = true;
            continue; // for the smart tracker check dict and look for last found position
        }

        for (const cv::Point2f &center : centers) {
            float distance = cv::norm(center - last_positions_[i]);
            if (distance < smallest_distance) {
                smallest_distance = distance;
                closest_position = center;
            }
        }
        coordinates[i] = closest_position;
    }

    // Recovery
    if (recovery_needed) {
        std::cout << "Should recover missing point if possible" << std::endl;
    }

    return coordinates;
}

void SimpleTracker::set_config(const MaskConfig &config) {
    mask_creator_.set_config(config);
}

void SimpleTracker::set_first_frame(bool first_frame) {
    first_frame_ = first_frame;
}