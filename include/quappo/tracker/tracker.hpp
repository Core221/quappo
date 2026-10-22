#pragma once

#include <iostream>
#include <map>
#include <string>
#include <memory>
#include <utility>

#include <QObject>
#include <QDir>

#include "quappo/table/dataset.hpp"
#include "quappo/tracker/tracker_worker.hpp"

class Tracker : public QObject
{
    Q_OBJECT

public:
    explicit Tracker(QObject* parent = nullptr);
 
signals:
    void coordinate_ready(const std::string& video_id, int frame, const std::map<std::string, cv::Point2f>& coordinates);
    void tracker_progress_changed(int value);
    void tracker_state_changed(bool value);
    void tracker_requests_datasets_changed(bool all_videos_selected);

public slots:
    void on_all_videos_selected_changed(bool value);
    void on_start_stop_tracker_button_clicked();
    void on_tracker_changed(int index);
    void on_sample_id_table_changed(const std::string& video_id, const std::vector<std::string>& sample_id);
    void on_progress_changed(const std::string& video_id, double progress);
    void on_table_datasets_to_tracker_changed(const std::vector<Dataset>& datasets);
    void on_start_tracking_at_frame_changed(const std::string& video_id, int starting_frame);
    void on_dataset_cleared_changed(const std::string& id);
    void on_mask_settings_changed(const MaskConfig& config);

private:
    std::vector<std::unique_ptr<TrackerWorker>>tracker_workers_;
    std::map<std::string, double> progress_workers_;
    int tracker_type_;
    bool all_videos_selected_;
    bool tracker_started_;
    int start_tracking_at_;
    MaskConfig config_;

    TrackerWorker* get_tracker_worker(const std::string& id);
};




