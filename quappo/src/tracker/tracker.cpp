#include "quappo/tracker/tracker.hpp"
#include <iostream>

Tracker::Tracker(QObject* parent): 
    QObject(parent),
    video_folder_path_(),
    active_video_path_(),
    tracker_workers_(),
    tracker_id_(0),
    all_videos_selected_(false),
    tracker_started_(false)
{
}


void Tracker::on_video_folder_changed(const QString& text)
{
    video_folder_path_ = text;
}

void Tracker::on_video_path_changed(const QString& text)
{
    active_video_path_ = text;

}

void Tracker::on_all_videos_selected_changed(bool value)
{
    all_videos_selected_ = value;
}

void Tracker::on_start_stop_tracker_button_clicked()
{
    if(!tracker_started_)
    {
        if(!all_videos_selected_)
        {
            if(create_tracker_worker(active_video_path_)){
                tracker_workers_.back()->start();
            }else{
                TrackerWorker* worker = get_tracker_worker(active_video_path_);
                if(worker != nullptr){
                    worker->start();
                }
            }
        }
        else{
            QDir dir(video_folder_path_);
            const QFileInfoList video_files = dir.entryInfoList(QStringList() << "*.mp4", QDir::Files | QDir::Readable, QDir::Name);
            for (const QFileInfo& file_info : video_files)
            {
                if(create_tracker_worker(file_info.absoluteFilePath())){
                    tracker_workers_.back()->start();
                }else{
                    TrackerWorker* worker = get_tracker_worker(file_info.absoluteFilePath());
                    if(worker != nullptr){
                        worker->start();
                    }
                }
            }
        }
        tracker_started_ = true;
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
    tracker_id_ = index;
}

bool Tracker::create_tracker_worker(const QString& id)
{
    for(const std::unique_ptr<TrackerWorker>& tracker_worker: tracker_workers_)
    {
        if(tracker_worker->get_video_path() == id){
            return false;
        }
    }
    tracker_workers_.push_back(std::make_unique<TrackerWorker>(id, tracker_id_));
    connect(tracker_workers_.back().get(), &TrackerWorker::coordinate_ready, this, &Tracker::coordinate_ready);
    connect(tracker_workers_.back().get(), &TrackerWorker::progress_changed, this, &Tracker::on_progress_changed);
    return true;
}

bool Tracker::create_tracker_worker(const QString& id, const std::vector<QString>& sample_ids)
{
    for(const std::unique_ptr<TrackerWorker>& tracker_worker: tracker_workers_)
    {
        if(tracker_worker->get_video_path() == id){
            return false;
        }
    }
    tracker_workers_.push_back(std::make_unique<TrackerWorker>(id, tracker_id_, sample_ids));
    connect(tracker_workers_.back().get(), &TrackerWorker::coordinate_ready, this, &Tracker::coordinate_ready);
    connect(tracker_workers_.back().get(), &TrackerWorker::progress_changed, this, &Tracker::on_progress_changed);
    return true;
}

TrackerWorker* Tracker::get_tracker_worker(const QString& id)
{
    for(const std::unique_ptr<TrackerWorker>& tracker_worker: tracker_workers_)
    {
        if(tracker_worker->get_video_path() == id){
            return tracker_worker.get();
        }
    }
    return nullptr;
}

void Tracker::on_sample_id_table_changed(const QString& video_id, const std::vector<QString>& sample_ids)
{
    TrackerWorker* worker = get_tracker_worker(video_id);
    if(worker != nullptr){
        worker->set_sample_ids(sample_ids);
    }{
        create_tracker_worker(video_id, sample_ids);
    }

}

void Tracker::on_progress_changed(const QString& video_id, double progress)
{
    if(all_videos_selected_){
        progress_workers_[video_id] = progress;
        double total_progress = 0.0;
        for (QHash<QString, double>::const_iterator it = progress_workers_.cbegin(); it != progress_workers_.cend(); it++)
        {
            total_progress += it.value();
        }
        emit tracker_progress_changed(static_cast<int>((total_progress / progress_workers_.size())*100));
    }else
    {
        emit tracker_progress_changed(static_cast<int>(progress*100));
    }
}