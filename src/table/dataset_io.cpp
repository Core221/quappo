
#include "quappo/table/dataset_io.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <unordered_set>

DatasetIO::DatasetIO() = default;

// ============================================================
// Export
// ============================================================

bool DatasetIO::export_csv(const Dataset &dataset, const std::string &file_path) const {
    std::ofstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Error opening file: " << file_path << '\n';
        return false;
    }

    // Header
    file << "frame,time";

    for (const Sample &sample : dataset.samples()) {
        file << "," << sample.id() << "_x"
             << "," << sample.id() << "_y";
    }

    file << '\n';

    // Content
    const std::size_t frame_count = dataset.frame_count();

    for (std::size_t frame = 0; frame < frame_count; ++frame) {
        file << frame << "," << dataset.time(static_cast<int>(frame));

        for (const Sample &sample : dataset.samples()) {
            if (frame < sample.size()) {
                const cv::Point2f &point = sample.coordinate(static_cast<int>(frame));

                file << "," << point.x << "," << point.y;
            } else {
                file << ",,";
            }
        }

        file << '\n';
    }

    return file.good();
}

// ============================================================
// Import
// ============================================================

Dataset DatasetIO::import_csv(const std::string &file_path) {
    std::ifstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Could not open file: " << file_path << '\n';
        return Dataset();
    }

    Dataset dataset;
    std::string line;

    // --------------------------------------------------------
    // Header
    // --------------------------------------------------------

    if (!std::getline(file, line)) {
        return Dataset();
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    const std::vector<std::string> header = split(line, ',');

    if (header.size() < 2 || header[0] != "frame" || header[1] != "time") {
        std::cerr << "Invalid header format\n";
        return Dataset();
    }

    for (std::size_t i = 2; i < header.size(); i += 2) {
        if (i + 1 >= header.size()) {
            std::cerr << "Uneven sample dimensions\n";
            return Dataset();
        }

        const std::string &x_column = header[i];
        const std::string &y_column = header[i + 1];

        if (x_column.size() < 2 || y_column.size() < 2) {
            return Dataset();
        }

        const char x_suffix = x_column.back();
        const char y_suffix = y_column.back();

        if (x_column[x_column.size() - 2] != '_' || y_column[y_column.size() - 2] != '_' ||
            (x_suffix != 'x' && x_suffix != 'X') || (y_suffix != 'y' && y_suffix != 'Y')) {
            return Dataset();
        }

        const std::string sample_id = x_column.substr(0, x_column.size() - 2);

        const std::string y_sample_id = y_column.substr(0, y_column.size() - 2);

        if (sample_id.empty() || sample_id != y_sample_id) {
            return Dataset();
        }

        if (dataset.contains_sample(sample_id)) {
            std::cerr << "Duplicate sample ID: " << sample_id << '\n';
            return Dataset();
        }

        dataset.add_sample(sample_id);
    }

    // --------------------------------------------------------
    // Content
    // --------------------------------------------------------

    std::unordered_set<int> imported_frames;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        const std::vector<std::string> row = split(line, ',');

        if (row.size() != header.size()) {
            std::cerr << "Row has not the same dimension as header\n";
            return Dataset();
        }

        // Frame and time
        int frame;
        double time;

        try {
            std::size_t parsed = 0;

            frame = std::stoi(row[0], &parsed);

            if (parsed != row[0].size() || frame < 0) {
                return Dataset();
            }

            time = std::stod(row[1], &parsed);

            if (parsed != row[1].size() || !std::isfinite(time) || time < 0.0) {
                return Dataset();
            }
        } catch (const std::exception &) {
            return Dataset();
        }

        if (!imported_frames.insert(frame).second) {
            std::cerr << "Duplicate frame index: " << frame << '\n';
            return Dataset();
        }

        dataset.set_time(frame, time);

        // Coordinates
        const std::vector<Sample> &samples = dataset.samples();

        for (std::size_t i = 0; i < samples.size(); ++i) {
            const std::size_t x_index = 2 + i * 2;
            const std::size_t y_index = x_index + 1;

            float x = std::numeric_limits<float>::quiet_NaN();
            float y = std::numeric_limits<float>::quiet_NaN();

            try {
                std::size_t parsed = 0;

                if (!row[x_index].empty()) {
                    x = std::stof(row[x_index], &parsed);

                    if (parsed != row[x_index].size() || !std::isfinite(x)) {
                        return Dataset();
                    }
                }

                if (!row[y_index].empty()) {
                    y = std::stof(row[y_index], &parsed);

                    if (parsed != row[y_index].size() || !std::isfinite(y)) {
                        return Dataset();
                    }
                }
            } catch (const std::exception &) {
                return Dataset();
            }

            // A coordinate must have both components.
            if (row[x_index].empty() || row[y_index].empty()) {
                x = std::numeric_limits<float>::quiet_NaN();
                y = std::numeric_limits<float>::quiet_NaN();
            }

            dataset.set_coordinate(samples[i].id(), frame, cv::Point2f(x, y));
        }
    }

    return dataset;
}

// ============================================================
// Helpers
// ============================================================

std::vector<std::string> DatasetIO::split(const std::string &str, char delimiter) {
    std::vector<std::string> result;

    result.reserve(1 + std::count(str.begin(), str.end(), delimiter));

    std::size_t start = 0;
    std::size_t pos;

    while ((pos = str.find(delimiter, start)) != std::string::npos) {
        result.emplace_back(str, start, pos - start);
        start = pos + 1;
    }

    result.emplace_back(str, start);

    return result;
}
