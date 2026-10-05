#include "quappo/video_player.hpp"

VideoPlayer::VideoPlayer(QObject* parent): 
    QObject(parent)
{
    video_reader_ = new VideoReader(this);
}

VideoPlayer::~VideoPlayer()
{
}

void VideoPlayer::on_video_path_changed(const QString& text)
{
    bool success = video_reader_->load_video(text);
    if(success){
        //Load video informations
        total_frames_ = video_reader_->get_total_frames();
        total_time_ = video_reader_->get_total_time();
        fps_ = video_reader_->get_fps();
        video_width_ = video_reader_->get_video_width();
        video_height_ = video_reader_->get_video_height();

        emit video_frame_ready(video_reader_->seek_frame(0));

    }else{
        std::cout << "Video couldn't be loaded" << std::endl;
    }
}

void VideoPlayer::on_seek_frame(int value)
{
    video_frame_ = video_reader_->seek_frame(value);
    current_frame_ = value;
}

void VideoPlayer::on_reset_button_clicked()
{
    video_frame_ = video_reader_->seek_frame(0);
    current_frame_ = 0;
}

void VideoPlayer::on_skip_frames(int value)
{
    if(value + current_frame_ > total_frames_){
        video_frame_ = video_reader_->seek_frame(total_frames_);
        current_frame_ = total_frames_;
    }else if(value + current_frame_ < 0){
        video_frame_ = video_reader_->seek_frame(0);
        current_frame_ = 0;
    }else{
        video_frame_ = video_reader_->seek_frame(value + current_frame_);
        current_frame_ = value + current_frame_;
    }
}

void VideoPlayer::on_play_pause_button_clicked()
{
}

void VideoPlayer::on_playback_speed_changed(double value)
{
}

void VideoPlayer::on_pipette_button_clicked()
{
}

void VideoPlayer::on_rectangle_button_clicked()
{
}

void VideoPlayer::on_tail_changed(int value)
{
}

void VideoPlayer::on_show_all_button_clicked()
{
}

void VideoPlayer::on_mask_to_video_player(const QImage& image)
{
}

void VideoPlayer::on_coordinates_ready(const QVector<Coordinate>& coordinates)
{
}

