#pragma once

#include <QObject>
#include <QPointF>
#include <QImage>

class Tracker : public QObject
{
    Q_OBJECT

public:
    explicit Tracker(QObject* parent = nullptr);
    ~Tracker();

signals:
    void tracker_requests_mask(const QImage& image);
    void coordinate_ready(const QPointF& coordinate);
    void tracker_progress_changed(int value);

public slots:
    void on_video_folder_changed(const QString& text);
    void on_video_path_changed(const QString& text);
    void on_all_videos_selected_changed(bool value);
    void on_start_stop_tracker_button_clicked();
    void on_tracker_changed(int index);
    void on_mask_to_tracker(const QImage& image);

private:
    bool tracker_running_;
    int type_;

};
