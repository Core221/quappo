#include <iostream>
#include "quappo/tracker/tracker_worker.hpp"

TrackerWorker::TrackerWorker(QObject* parent):
    QObject(parent),
    video_path_(),
    tracker_(std::make_unique<BaseTracker>()),
    video_reader_(std::make_unique<VideoReader>()),
    mask_(std::make_unique<Mask>()),
    thread_(std::make_unique<QThread>()),
    is_running_(false),
    progress_(0.0)
{
    set_tracker_id(0);
    moveToThread(thread_.get());
    connect(thread_.get(), &QThread::started, this, &TrackerWorker::run);
}

TrackerWorker::TrackerWorker(const QString& video_path, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    tracker_(std::make_unique<BaseTracker>()),
    video_reader_(std::make_unique<VideoReader>()),
    mask_(std::make_unique<Mask>()),
    thread_(std::make_unique<QThread>()),
    is_running_(false),
    progress_(0.0)
{
    set_tracker_id(0);
    moveToThread(thread_.get());
    connect(thread_.get(), &QThread::started, this, &TrackerWorker::run);
}

TrackerWorker::TrackerWorker(const QString& video_path, int tracker_id, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    tracker_(std::make_unique<BaseTracker>()),
    video_reader_(std::make_unique<VideoReader>()),
    mask_(std::make_unique<Mask>()),
    thread_(std::make_unique<QThread>()),
    is_running_(false),
    progress_(0.0)
{
    set_tracker_id(tracker_id); //tracker type
    moveToThread(thread_.get());
    connect(thread_.get(), &QThread::started, this, &TrackerWorker::run);
}

TrackerWorker::TrackerWorker(const QString& video_path, int tracker_id, const std::vector<QString>& sample_ids, QObject* parent):
    QObject(parent),
    video_path_(video_path),
    sample_ids_(sample_ids),
    tracker_(std::make_unique<BaseTracker>()),
    video_reader_(std::make_unique<VideoReader>()),
    mask_(std::make_unique<Mask>()),
    thread_(std::make_unique<QThread>()),
    is_running_(false),
    progress_(0.0)
{
    set_tracker_id(tracker_id); //tracker type
    moveToThread(thread_.get());
    connect(thread_.get(), &QThread::started, this, &TrackerWorker::run);
}

void TrackerWorker::run()
{
    video_reader_->load_video(video_path_);
    size_t total_frames = video_reader_->get_total_frames();
    for(size_t frame_index = 0; frame_index < total_frames && is_running_; frame_index++)
    {
        QImage video_frame = video_reader_->get_next_frame(); 
        //cv::Mat mask_frame = mask_->create_mask_(frame); TODO
        cv::Mat mask_frame(video_frame.height(), video_frame.width(), CV_8UC3, const_cast<uchar*>(video_frame.constBits()), video_frame.bytesPerLine());
        
        QHash<QString, QPointF> coordinates = tracker_->track(sample_ids_, mask_frame);  //track: std::vector<QString> sample_id, cv::Mat mask_frame
        emit coordinate_ready(video_path_, static_cast<int>(frame_index), coordinates);
        emit progress_changed(video_path_, static_cast<double>(frame_index + 1) / static_cast<double>(total_frames));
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
    if(!thread_->isRunning()){
        thread_->start();
    }
}

void TrackerWorker::stop()
{
    is_running_ = false;
}


const QString& TrackerWorker::get_video_path() const
{
    return video_path_;
}

void TrackerWorker::set_video_path(const QString& video_path)
{
    video_path_ = video_path;
}

const std::vector<QString>& TrackerWorker::get_sample_ids() const
{
    return sample_ids_;
}

void TrackerWorker::set_sample_ids(const std::vector<QString>& sample_ids)
{
    sample_ids_ = sample_ids;
}

int TrackerWorker::get_tracker_id() const
{
    return tracker_id_;
}

void TrackerWorker::set_tracker_id(int id)
{
    tracker_id_ = id;
    if(tracker_id_ == 0){
        tracker_ = std::make_unique<SimpleTracker>();
    }
    /*else if(tracker_id_ == 1){
        tracker_ = std::make_unique<AdvancedTracker>();
    }
    else if(tracker_id_ == 2){
        tracker_ = std::make_unique<MLTracker>();
    }*/
    else{
        throw std::invalid_argument("Unknown tracker type");
    }
}