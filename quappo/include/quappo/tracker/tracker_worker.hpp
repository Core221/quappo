#pragma once

#include <QObject>
#include <QPointF>
#include <QImage>
#include <QString>
#include <QHash>
#include <QThread>
#include <vector>

#include "quappo/video_reader.hpp"
#include "quappo/mask.hpp"
#include "quappo/tracker/base_tracker.hpp"
#include "quappo/tracker/simple_tracker.hpp"

class TrackerWorker : public QObject
{
    Q_OBJECT

public:
    explicit TrackerWorker(QObject* parent = nullptr);
    explicit TrackerWorker(const QString& video_path, QObject* parent = nullptr);
    explicit TrackerWorker(const QString& video_path, int tracker_id, QObject* parent = nullptr);
    explicit TrackerWorker(const QString& video_path, int tracker_id, const std::vector<QString>& sample_ids, QObject* parent = nullptr);
    
    void start();
    void stop();
    
    const QString& get_video_path() const;
    void set_video_path(const QString& video_path);

    const std::vector<QString>& get_sample_ids() const;
    void set_sample_ids(const std::vector<QString>& sample_ids);

    int get_tracker_id() const;
    void set_tracker_id(int id);

private:
    QString video_path_;
    std::vector<QString> sample_ids_;
    std::unique_ptr<BaseTracker> tracker_;
    std::unique_ptr<VideoReader> video_reader_;
    std::unique_ptr<Mask> mask_;
    int tracker_id_;    
    std::unique_ptr<QThread> thread_;
    bool is_running_;
    double progress_;

    void run();

signals:
    void coordinate_ready(const QString& video_id, int frame, const QHash<QString, QPointF>& coordinates);
    void progress_changed(const QString& video_id, double progress);

public slots:


};
