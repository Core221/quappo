#pragma once

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>


#include <QDir>
#include <QObject>


#include "quappo/table/dataset.hpp"
#include "quappo/tracker/tracker_worker.hpp"

class Tracker : public QObject {
    Q_OBJECT

  public:
    explicit Tracker(QObject *parent = nullptr);

  signals:
    void coordinate_ready(const std::string &video_id, int frame,
                          const std::map<std::string, cv::Point2f> &coordinates);
    void tracker_progress_changed(int value);
    void tracker_state_changed(const std::string &id, bool value);
    void tracker_request_datasets_changed();
    void tracker_request_dataset_changed(const std::string &id);

  public slots:
    void on_video_folder_changed(const std::string &text);
    void on_video_path_changed(const std::string &text);
    void on_all_videos_selected_changed(bool value);
    void on_start_stop_tracker_button_clicked(const std::string &text);
    void on_tracker_changed(int index);
    void on_sample_id_table_changed(const std::string &video_id,
                                    const std::vector<std::string> &sample_id);
    void on_progress_changed(const std::string &video_id, float progress);
    void on_table_datasets_to_tracker_changed(const std::vector<Dataset> &datasets);
    void on_start_tracking_at_frame_changed(const std::string &video_id, int starting_frame);
    void on_dataset_cleared_changed(const std::string &id);
    void on_mask_settings_changed(const MaskConfig &config);
    void on_start_tracking_from_clicked(const std::string &id, int index);

  private:
    std::vector<std::unique_ptr<TrackerWorker>> tracker_workers_;
    std::map<std::string, float> tracker_progress_;
    int tracker_type_;
    bool all_videos_selected_;
    MaskConfig config_;

    void start_tracker_worker(const std::string &id);
    void stop_tracker_worker(const std::string &id);
    void stop_tracker_workers();
    void delete_tracker_worker(const std::string &id);
    TrackerWorker *get_tracker_worker(const std::string &id);
    TrackerWorker *create_tracker_worker(const std::string &id);
};
