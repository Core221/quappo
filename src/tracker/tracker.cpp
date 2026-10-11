#include "quappo/tracker/tracker.hpp"
#include <iostream>

Tracker::Tracker(QObject* parent): 
    QObject(parent),
    tracker_workers_(),
    tracker_type_(0),
    all_videos_selected_(false),
    tracker_started_(false),
    start_tracking_at_(0)
{

}

void Tracker::on_all_videos_selected_changed(bool value)
{
    all_videos_selected_ = value;
}

void Tracker::on_start_stop_tracker_button_clicked()
{
    if(!tracker_started_)
    {
        tracker_started_ = true;
        emit tracker_requests_datasets_changed(all_videos_selected_);
    }
    else{
        for(const std::unique_ptr<TrackerWorker>& tracker_worker: tracker_workers_)
        {
            tracker_worker->stop();
        }
        tracker_started_ = false;
    }
    emit tracker_state_changed(tracker_started_);
}

void Tracker::on_tracker_changed(int index)
{
    tracker_type_ = index;
}

void Tracker::on_sample_id_table_changed(const QString& video_id, const std::vector<QString>& sample_ids)
{
    TrackerWorker* worker = get_tracker_worker(video_id);
    if(worker != nullptr){
        worker->get_dataset().set_sample_ids(sample_ids);
    }

}

void Tracker::on_progress_changed(const QString& video_id, double progress)
{
    double total_progress = 0.0;
    if(all_videos_selected_){
        progress_workers_[video_id] = progress;
        for (QHash<QString, double>::const_iterator it = progress_workers_.cbegin(); it != progress_workers_.cend(); it++)
        {
            total_progress += it.value();
        }
        emit tracker_progress_changed(static_cast<int>((total_progress / progress_workers_.size())*100));
    }else
    {
        total_progress = progress;
        emit tracker_progress_changed(static_cast<int>(total_progress*100));
    }
    if(total_progress == 1){
        for(const std::unique_ptr<TrackerWorker>& tracker_worker: tracker_workers_)
        {
            tracker_worker->stop();
        }
        tracker_started_ = false;
        emit tracker_state_changed(tracker_started_);
    }
}

void Tracker::on_table_datasets_to_tracker_changed(const std::vector<Dataset>& datasets) 
{
    for(const Dataset& dataset: datasets)
    {
        //Create or get tracker worker
        TrackerWorker* worker = get_tracker_worker(dataset.get_id());
        if(worker == nullptr)
        {
            tracker_workers_.push_back(std::make_unique<TrackerWorker>(dataset.get_id()));
            worker = tracker_workers_.back().get();
            connect(worker, &TrackerWorker::progress_changed, this, &Tracker::on_progress_changed);
            connect(worker, &TrackerWorker::coordinate_ready, this, &Tracker::coordinate_ready);
        }

        //Load data to tracker
        worker->set_dataset(dataset);
        
        //Load tracker type
        if(tracker_type_ == 0)
        {
            worker->set_tracker(std::make_unique<SimpleTracker>(config_));
        }else{
            //TODO other trackers
            worker->set_tracker(std::make_unique<SimpleTracker>(config_));
        }
        
        //Set tracking modes
        worker->set_starting_point(start_tracking_at_);
        
        //Start if should track is enabled
        if(tracker_started_){
            worker->start();
        }
    }

}


TrackerWorker* Tracker::get_tracker_worker(const QString& id)
{
    for (const auto& worker : tracker_workers_) {
        if (worker->get_video_path() == id) return worker.get();
    }
    return nullptr;
}

void Tracker::on_start_tracking_at_frame_changed(QString video_id, int starting_point)
{
    std::cout << "Other starting point received" << starting_point << std::endl;
    start_tracking_at_ = starting_point;
    TrackerWorker*  worker = get_tracker_worker(video_id);
    if(worker != nullptr){
        worker->set_resume(false);
        worker->set_starting_point(starting_point);
    }
}

void Tracker::on_dataset_cleared_changed(const QString& video_id)
{
    std::cout << "Dataset cleard received" << std::endl;
    TrackerWorker* worker = get_tracker_worker(video_id);
    if(worker == nullptr){
        return;
    }
    tracker_started_ = false;
    
    worker->stop();
    worker->set_resume(false);
    worker->set_tracker(std::make_unique<SimpleTracker>(config_)); //TODO dynamic
    worker->set_starting_point(start_tracking_at_);
    emit tracker_progress_changed(0);
    emit tracker_progress_changed(tracker_started_);
    
}

void Tracker::on_mask_settings_changed(const MaskConfig& config)
{
    config_ = config;
}

