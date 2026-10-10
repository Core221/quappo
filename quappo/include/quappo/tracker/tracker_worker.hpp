#pragma once

#include <QObject>
#include <QPointF>
#include <QImage>
#include <QString>
#include <QHash>
#include <QThread>
#include <vector>

#include "quappo/dataset.hpp"
#include "quappo/video_reader.hpp"
#include "quappo/mask.hpp"
#include "quappo/tracker/base_tracker.hpp"
#include "quappo/tracker/simple_tracker.hpp"

class TrackerWorker : public QObject
{
    Q_OBJECT

public:
    explicit TrackerWorker(const QString& video_path, QObject* parent = nullptr);
    
    void start();
    void stop();

    const std::unique_ptr<BaseTracker>& get_tracker() const;
    void set_tracker(std::unique_ptr<BaseTracker> tracker);

    const QString& get_video_path() const;
    void set_video_path(const QString& video_path);

    const Dataset& get_dataset() const;
    Dataset& get_dataset();
    void set_dataset(const Dataset& dataset);

    size_t get_starting_point() const;
    void set_starting_point(size_t starting_point);

    bool get_resume() const;
    void set_resume(bool resume);

private:
    QString video_path_;
    Dataset dataset_;
    std::unique_ptr<BaseTracker> tracker_;
    std::unique_ptr<VideoReader> video_reader_;
    std::unique_ptr<QThread> thread_;
    bool is_running_;
    double progress_;
    bool resume_;
    
    size_t starting_point_;
    size_t current_point_;

    void run();

signals:
    void coordinate_ready(const QString& video_id, int frame, const QHash<QString, QPointF>& coordinates);
    void progress_changed(const QString& video_id, double progress);

};
