#include "quappo/video_reader.hpp"
#include <iostream>

VideoReader::VideoReader(QObject* parent): 
QObject(parent),
video_loaded_(false)
{
}

VideoReader::~VideoReader()
{
}


bool VideoReader::load_video(const QString& video_path)
{
    if (!cap_.open(video_path.toStdString()))
        return false;
    video_loaded_ = cap_.isOpened();
    return video_loaded_;
}

QImage VideoReader::get_next_frame()
{
    if(!video_loaded_){
        return QImage();
    }
    cv::Mat frame;
    if (!cap_.read(frame) || frame.empty())
        return QImage();

    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
    return QImage(frame.data, frame.cols,frame.rows, static_cast<int>(frame.step), QImage::Format_RGB888).copy();
}

void VideoReader::skip_frame(){
    if (!video_loaded_)
    {
        return;
    }

    cap_.grab();
}

QImage VideoReader::seek_frame(int value)
{
    if(!video_loaded_){
        return QImage();
    }
    cap_.set(cv::CAP_PROP_POS_FRAMES, value);
    cv::Mat frame;
    if (!cap_.read(frame) || frame.empty())
        return {};

    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
    return QImage(frame.data, frame.cols,frame.rows, static_cast<int>(frame.step), QImage::Format_RGB888).copy();
}

int VideoReader::get_total_frames() const
{
    if(!video_loaded_){
        return 0;
    }
    return static_cast<int>(cap_.get(cv::CAP_PROP_FRAME_COUNT));
}

double VideoReader::get_total_time() const
{
    if(!video_loaded_){
        return 0.0;
    }
    return cap_.get(cv::CAP_PROP_FRAME_COUNT) / cap_.get(cv::CAP_PROP_FPS);
}

double VideoReader::get_fps() const
{
    if(!video_loaded_){
        return 0.0;
    }
    return cap_.get(cv::CAP_PROP_FPS);
}

int VideoReader::get_video_width() const
{
    if(!video_loaded_){
        return 0;
    }
    return static_cast<int>(cap_.get(cv::CAP_PROP_FRAME_WIDTH));
}

int VideoReader::get_video_height() const
{
    if(!video_loaded_){
        return 0;
    }
    return static_cast<int>(cap_.get(cv::CAP_PROP_FRAME_HEIGHT));
}

