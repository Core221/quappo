#pragma once

#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>


#include <QObject>
#include <QTimer>

class VideoReader : public QObject {
    Q_OBJECT

  public:
    explicit VideoReader(QObject *parent = nullptr);

    bool load_video(const std::string &video_path);
    cv::Mat get_next_frame();
    void skip_frame();
    cv::Mat seek_frame(int value);

    int get_total_frames() const;
    double get_total_time() const;
    double get_fps() const;
    int get_video_width() const;
    int get_video_height() const;
    bool is_loaded() const;

  private:
    cv::VideoCapture cap_;
    bool video_loaded_;
};
