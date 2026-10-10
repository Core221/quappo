#pragma once

#include <QObject>
#include <QPointF>
#include <QImage>
#include <QDir>
#include <memory>
#include <utility>

#include "quappo/dataset.hpp"
#include "quappo/tracker/tracker_worker.hpp"

class Tracker : public QObject
{
    Q_OBJECT

public:
    explicit Tracker(QObject* parent = nullptr);
 
signals:
    void coordinate_ready(const QString& video_id, int frame, const QHash<QString, QPointF>& coordinates);
    void tracker_progress_changed(int value);
    void tracker_state_changed(bool value);
    void tracker_requests_datasets_changed(bool all_videos_selected);

public slots:
    void on_all_videos_selected_changed(bool value);
    void on_start_stop_tracker_button_clicked();
    void on_tracker_changed(int index);
    void on_sample_id_table_changed(const QString& video_id, const std::vector<QString>& sample_id);
    void on_progress_changed(const QString& video_id, double progress);
    void on_table_datasets_to_tracker_changed(const std::vector<Dataset>& datasets);
    void on_start_tracking_at_frame_changed(QString video_id, int starting_frame);
    void on_dataset_cleared_changed(const QString& id);
    void on_mask_settings_changed(const MaskConfig& config);

private:
    std::vector<std::unique_ptr<TrackerWorker>>tracker_workers_;
    QHash<QString, double> progress_workers_;
    int tracker_type_;
    bool all_videos_selected_;
    bool tracker_started_;
    int start_tracking_at_;
    MaskConfig config_;

    TrackerWorker* get_tracker_worker(const QString& id);
};




