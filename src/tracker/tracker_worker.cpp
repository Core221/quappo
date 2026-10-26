#include "quappo/tracker/tracker_worker.hpp"


TrackerWorker::TrackerWorker(const std::string& video_path, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    tracker_(nullptr),
    video_reader_(std::make_unique<VideoReader>()),
    thread_(std::make_unique<QThread>()),
    is_running_(false),
    progress_(0.0),
    resume_(false),
    starting_point_(0),
    current_point_(0)
{
    moveToThread(thread_.get());
    connect(thread_.get(), &QThread::started, this, &TrackerWorker::run);
}

void TrackerWorker::run()
{
    video_reader_->load_video(video_path_);
    if(!video_reader_->is_loaded()){
        is_running_ = false;
        thread_->quit();
        return;
    }

    size_t total_frames = video_reader_->get_total_frames();
    cv::Mat frame =  video_reader_->seek_frame(current_point_);

    resume_ = true;
    for(size_t frame_index = current_point_; frame_index < total_frames && is_running_; frame_index++)
    {
        std::map<std::string, cv::Point2f> coordinates = tracker_->track(frame, frame_index, dataset_);
        emit coordinate_ready(video_path_, static_cast<int>(frame_index), coordinates);
        emit progress_changed(video_path_, static_cast<double>(frame_index + 1) / static_cast<double>(total_frames));

        frame = video_reader_->get_next_frame();
        current_point_++;
    }
    is_running_ = false;
    thread_->quit();
}

void TrackerWorker::start()
{
    if(is_running_){
        return;
    }
    is_running_ = true;
    if(!resume_){
        current_point_ = starting_point_;
    }
    if(!thread_->isRunning()){
        thread_->start();
    }
}

void TrackerWorker::stop()
{
    is_running_ = false;
}


const std::string& TrackerWorker::get_video_path() const
{
    return video_path_;
}

void TrackerWorker::set_video_path(const std::string& video_path)
{
    video_path_ = video_path;
}

const Dataset& TrackerWorker::get_dataset() const
{
    return dataset_;
}

Dataset& TrackerWorker::get_dataset()
{
    return dataset_;
}

void TrackerWorker::set_dataset(const Dataset& dataset)
{
    dataset_ = dataset;
}

size_t TrackerWorker::get_starting_point() const
{
    return starting_point_;
}

void TrackerWorker::set_starting_point(size_t starting_point)
{
    starting_point_ = starting_point;
}

bool TrackerWorker::get_resume() const
{
    return resume_;
}

void TrackerWorker::set_resume(bool resume)
{
    resume_ = resume;
}

const std::unique_ptr<BaseTracker>& TrackerWorker::get_tracker() const
{
    return tracker_;
}

void TrackerWorker::set_tracker(std::unique_ptr<BaseTracker> tracker)
{
    tracker_ = std::move(tracker);
}

