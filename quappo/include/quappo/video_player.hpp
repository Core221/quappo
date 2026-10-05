#pragma once

#include <QObject>
#include <QQueue>
#include <QImage>
#include "quappo/coordinate.hpp"
#include "quappo/video_reader.hpp"

struct Frame{
    QImage image;
    int number;
    double time;
    int generation;
};

class VideoPlayer: public QObject
{
    Q_OBJECT

public:
    explicit VideoPlayer(QObject* parent = nullptr);
    ~VideoPlayer();
    

signals:
    void video_player_requests_mask(const QImage& image);
    void coordinates_requested(int current_frame, int tail_length);
    void current_frame_changed(int value);
    void current_time_changed(double value);
    void fps_changed(double value);
    void total_time_changed(double value);
    void total_frames_changed(int value);
    void video_frame_ready(const QImage& image);
    void mask_frame_ready(const QImage& image);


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
    void on_mask_to_video_player(const QImage& image);
    void on_coordinates_ready(const QVector<Coordinate>& coordinates);
    void on_video_path_changed(const QString& text);

private:
    QTimer* playback_timer_;
    VideoReader* video_reader_;

    QQueue<Frame> video_buffer_;
    QQueue<Frame> mask_buffer_;

    QImage video_frame_;
    int current_frame_;
    double current_time_;
    int total_frames_;
    double total_time_;
    double fps_;
    int video_width_;
    int video_height_;
};
