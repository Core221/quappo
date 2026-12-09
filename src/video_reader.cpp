#include "quappo/video_reader.hpp"

VideoReader::VideoReader(QObject* parent): 
QObject(parent),
video_loaded_(false)
{
}

bool VideoReader::load_video(const std::string& video_path)
{
    video_loaded_ = false;
    cap_.release();
    if (!cap_.open(video_path))
    {
        return false;
    }
    video_loaded_ = cap_.isOpened();
    return video_loaded_;
}


cv::Mat VideoReader::get_next_frame()
{
    if (!video_loaded_){
        return cv::Mat();
    }
    cv::Mat frame;
    if (!cap_.read(frame) || frame.empty()) {
        return {};
    }
    return frame;
}



void VideoReader::skip_frame(){
    if (!video_loaded_)
    {
        return;
    }
    cap_.grab();
}

cv::Mat VideoReader::seek_frame(int value)
{
    if(!video_loaded_){
        return cv::Mat();
    }
    if(value < 0 || value >= get_total_frames())
    {
        return cv::Mat();
    }
    cap_.set(cv::CAP_PROP_POS_FRAMES, value);
    cv::Mat frame;
    if (!cap_.read(frame) || frame.empty())
        return cv::Mat();
    return frame;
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

bool VideoReader::is_loaded() const
{
    return video_loaded_;
}