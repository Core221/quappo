#pragma once

#include <QObject>
#include <QTimer>
#include <QString>
#include <QImage>
#include <opencv2/opencv.hpp>

class VideoReader : public QObject
{
    Q_OBJECT

public:
    explicit VideoReader(QObject* parent = nullptr);
    ~VideoReader();

    bool load_video(const QString& video_path);
    QImage get_next_frame();
    void skip_frame();
    QImage seek_frame(int value);

    int get_total_frames() const;
    double get_total_time() const;
    double get_fps() const;
    int get_video_width() const;
    int get_video_height() const;

private:
    cv::VideoCapture cap_;
    bool video_loaded_;
};
