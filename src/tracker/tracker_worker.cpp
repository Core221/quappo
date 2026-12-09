#include "quappo/tracker/tracker_worker.hpp"


TrackerWorker::TrackerWorker(const std::string& video_path, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    tracker_(nullptr),
    video_reader_(std::make_unique<VideoReader>()),
    is_running_(false),
    thread_(nullptr),
    progress_(0.0),
    current_frame_(0)
{
}
TrackerWorker::~TrackerWorker()
{
    stop();
}

void TrackerWorker::run()
{
    if (!tracker_)
    {
        is_running_ = false;
        return;
    }

    video_reader_->load_video(video_path_);

    if (!video_reader_->is_loaded())
    {
        is_running_ = false;
        return;
    }

    const size_t total_frames = video_reader_->get_total_frames();

    if (current_frame_ >= total_frames)
    {
        is_running_ = false;
        return;
    }

    cv::Mat frame = video_reader_->seek_frame(current_frame_);

    for (size_t frame_index = current_frame_; frame_index < total_frames && is_running_; frame_index++)
    {
        if (frame.empty())
        {
            break;
        }

        const std::map<std::string, cv::Point2f> coordinates = tracker_->track(frame, frame_index, dataset_);
        current_frame_ = frame_index + 1;
        progress_ = static_cast<float>(current_frame_) / static_cast<float>(total_frames);

        emit coordinate_ready(video_path_, static_cast<int>(frame_index), coordinates);

        emit progress_changed(video_path_, progress_);
        if (frame_index + 1 < total_frames)
        {
            frame = video_reader_->get_next_frame();
        }
    }
    is_running_ = false;
}


void TrackerWorker::start()
{
    bool expected = false;
    if (!is_running_.compare_exchange_strong(expected, true))
    {
        return;
    }
    if (thread_)
    {
        thread_->wait();
        delete thread_;
        thread_ = nullptr;
    }
    thread_ = QThread::create([this]()
    {
        run();
    });

    thread_->start();
}

void TrackerWorker::stop()
{
    is_running_ = false;
    if (thread_)
    {
        thread_->wait();
        delete thread_;
        thread_ = nullptr;
    }
}

std::string TrackerWorker::get_video_path() const
{
    return video_path_;
}

void TrackerWorker::set_video_path(const std::string& video_path)
{
    if (is_running_){
        return;
    }   
    video_path_ = video_path;
}

Dataset TrackerWorker::get_dataset() const
{
    return dataset_;
}

void TrackerWorker::set_dataset(const Dataset& dataset)
{
    if (is_running_){
        return;
    }   
    dataset_ = dataset;
}

size_t TrackerWorker::get_current_frame()
{
    return current_frame_;
}

void TrackerWorker::set_current_frame(size_t index)
{
    if (is_running_){
        return;
    } 
    current_frame_ = index;
}


const std::unique_ptr<BaseTracker>& TrackerWorker::get_tracker() const
{
    return tracker_;
}

void TrackerWorker::set_tracker(std::unique_ptr<BaseTracker> tracker)
{
    if (is_running_){
        return;
    }   
    tracker_ = std::move(tracker);
}

bool TrackerWorker::is_running() const
{
    return is_running_.load();
}

float TrackerWorker::get_progress()
{
    return progress_;
}

void TrackerWorker::set_progress(float index)
{
    progress_ = index;
}