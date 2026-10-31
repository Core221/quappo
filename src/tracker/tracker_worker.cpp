#include "quappo/tracker/tracker_worker.hpp"


TrackerWorker::TrackerWorker(const std::string& video_path, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    tracker_(nullptr),
    video_reader_(std::make_unique<VideoReader>()),
    is_running_(false),
    progress_(0.0),
    current_frame_(0)
{
}

void TrackerWorker::run()
{
    video_reader_->load_video(video_path_);
    if(!video_reader_->is_loaded()){
        is_running_ = false;
        return;
    }

    size_t total_frames = video_reader_->get_total_frames();
    cv::Mat frame =  video_reader_->seek_frame(current_frame_);
    for(size_t frame_index = current_frame_; frame_index < total_frames && is_running_; frame_index++)
    {
        std::map<std::string, cv::Point2f> coordinates = tracker_->track(frame, frame_index, dataset_);
        progress_ = static_cast<float>(static_cast<float>((frame_index + 1)) / static_cast<float>(total_frames));
        emit coordinate_ready(video_path_, static_cast<int>(frame_index), coordinates);
        emit progress_changed(video_path_, progress_);

        frame = video_reader_->get_next_frame();
        current_frame_++;
    }
    is_running_ = false;
}

void TrackerWorker::start()
{
    bool expected = false;

    if (!is_running_.compare_exchange_strong(expected, true)) {
        return;
    }

    is_running_ = true;
    thread_ = QThread::create([this]() {run();});
    connect(thread_, &QThread::finished, thread_, &QObject::deleteLater);
    if(!thread_->isRunning()){
        thread_->start();
    }
}

void TrackerWorker::stop()
{
    is_running_ = false;
    if (thread_) {
        thread_->wait();
        thread_ = nullptr;
    }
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

size_t TrackerWorker::get_current_frame() const
{
    return current_frame_;
}

void TrackerWorker::set_current_frame(size_t index)
{
    current_frame_ = index;
}


const std::unique_ptr<BaseTracker>& TrackerWorker::get_tracker() const
{
    return tracker_;
}

void TrackerWorker::set_tracker(std::unique_ptr<BaseTracker> tracker)
{
    tracker_ = std::move(tracker);
}

bool TrackerWorker::is_running() const
{
    return is_running_.load();
}

float TrackerWorker::get_progress() const
{
    return progress_;
}

void TrackerWorker::set_progress(float index)
{
    progress_ = index;
}