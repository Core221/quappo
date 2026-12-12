#pragma once

#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>


#include <QApplication>
#include <QBrush>
#include <QElapsedTimer>
#include <QImage>
#include <QObject>
#include <QPainter>
#include <QPen>
#include <QPointF>
#include <QTimer>


#include "quappo/mask/mask_config.hpp"
#include "quappo/mask/mask_creator.hpp"
#include "quappo/video_reader.hpp"


class VideoPlayer : public QObject {
    Q_OBJECT

  public:
    explicit VideoPlayer(const MaskConfig &config, QObject *parent = nullptr);
    double get_playback_speed() const;
    int get_tail_length() const;
    int get_current_frame() const;
    void set_tail_length(int length);

  signals:
    void coordinates_requested(int current_frame, int tail_length);
    void current_frame_changed(int value);
    void current_time_changed(double value);
    void fps_changed(double value);
    void total_time_changed(double value);
    void total_frames_changed(int value);
    void video_frame_ready(const QImage &image);
    void mask_frame_ready(const QImage &image);
    void tail_changed(int value);
    void video_player_state_changed(bool state);

  public slots:
    void on_seek_frame(int value);
    void on_reset_button_clicked();
    void on_skip_frames(int value);
    void on_play_pause_button_clicked();
    void on_playback_speed_changed(double value);
    void on_pipette_button_clicked();
    void on_rectangle_button_clicked();
    void on_tail_changed(int value);
    void on_show_all_button_clicked();
    void on_coordinates_ready(const std::map<std::string, std::vector<QPointF>> &coordinates);
    void on_video_path_changed(const std::string &text);
    void on_mask_settings_changed(const MaskConfig &config);
    void on_load_csv_button_changed();

  private:
    QTimer *playback_timer_;
    QElapsedTimer playback_clock_;
    VideoReader *video_reader_;
    MaskCreator mask_creator_;

    std::vector<cv::Point2f> tail_;

    QImage video_frame_;
    QImage mask_frame_;
    int current_frame_;
    double current_time_;
    int total_frames_;
    double total_time_;
    int tail_length_;
    double fps_;
    double speed_;
    double accumulated_frames_;
    int video_width_;
    int video_height_;
    bool is_playing_;
    double next_frame_time_;
    bool read_next_frame_;

    void playback_step();
    void emit_status();
    void load_next_frame(cv::Mat frame);
};
