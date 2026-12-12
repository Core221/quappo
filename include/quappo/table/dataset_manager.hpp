#pragma once

#include <string>
#include <unordered_map>

#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"

class DatasetManager {

  public:
    DatasetManager();

    Dataset *get_dataset(const std::string &id);
    const Dataset *get_dataset(const std::string &id) const;

    std::vector<Dataset> get_datasets() const;

    Dataset *get_active_dataset();
    const Dataset *get_active_dataset() const;

    void set_active_dataset(const std::string &id);

    bool create_dataset(const std::string &id);

    bool find_next_missing_frame(int current_frame, std::string &sample_id, int frame);

    bool set_coordinate(const std::string &sample_id, int frame, const cv::Point2f &point);

    int get_sample_index(const std::string &sample_id) const;
    int get_missing_count() const;

    std::map<std::string, std::vector<cv::Point2f>> get_coordinates(int current_frame, int tail_length) const;

    bool set_coordinates(const std::string &video_id, int frame, const std::map<std::string, cv::Point2f> &coordinates);

    bool is_active_dataset(const std::string &id) const;
    int get_missing_count(const std::string &id) const;

    bool change_sample_id(int index, const std::string &id);
    std::string get_next_default_sample_id() const;

    bool add_sample(int index, bool place_right);
    bool remove_sample(int index);

    void clear_coordinates();

    bool load_csv(const std::string &path);
    bool save_csv(const std::string &path);

    bool set_total_frames(int total_frames);
    bool set_fps(double fps);

    void clear_table_cells(const std::map<std::string, std::vector<int>> &frames);

    void make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);

    void set_auto_id(bool enabled);
    bool get_auto_id() const;

  private:
    std::unordered_map<std::string, Dataset> datasets_;
    DatasetIO *dataset_io_;
    std::string active_dataset_id_;
    bool auto_id_;
};