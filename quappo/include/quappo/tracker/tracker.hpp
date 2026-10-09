#pragma once

#include <QObject>
#include <QPointF>
#include <QImage>
#include <QDir>
#include <memory>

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

public slots:
    void on_video_folder_changed(const QString& text);
    void on_video_path_changed(const QString& text);
    void on_all_videos_selected_changed(bool value);
    void on_start_stop_tracker_button_clicked();
    void on_tracker_changed(int index);
    void on_sample_id_table_changed(const QString& video_id, const std::vector<QString>& sample_id);
    void on_progress_changed(const QString& video_id, double progress);

private:
    QString video_folder_path_;
    QString active_video_path_;
    std::vector<std::unique_ptr<TrackerWorker>>tracker_workers_;
    QHash<QString, double> progress_workers_;
    int tracker_id_;

    bool all_videos_selected_;
    bool tracker_started_;
    
    bool create_tracker_worker(const QString& id);
    bool create_tracker_worker(const QString& id, const std::vector<QString>& sample_ids);
    TrackerWorker* get_tracker_worker(const QString& id);

};
