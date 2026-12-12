#include "quappo/tracker/tracker.hpp"

Tracker::Tracker(QObject *parent) : QObject(parent), tracker_workers_(), tracker_type_(0), all_videos_selected_(false) {}

// Start Stop Tracker

void Tracker::on_start_tracking_from_clicked(const std::string &id, int index) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (worker == nullptr) {
        worker = create_tracker_worker(id);
    }
    stop_tracker_worker(id);
    worker->set_current_frame(index);
    tracker_request_dataset_changed(id);
}

void Tracker::on_start_stop_tracker_button_clicked(const std::string &id) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (worker == nullptr) {
        worker = create_tracker_worker(id);
    }

    if (worker->is_running()) {
        if (all_videos_selected_) {
            stop_tracker_workers();
        } else {
            stop_tracker_worker(id);
        }

    } else {
        if (all_videos_selected_) {
            tracker_request_datasets_changed();
        } else {
            tracker_request_dataset_changed(id);
        }
    }
}

void Tracker::on_table_datasets_to_tracker_changed(const std::vector<Dataset> &datasets) {
    for (const Dataset &dataset : datasets) {
        std::string id = dataset.id();
        TrackerWorker *worker = get_tracker_worker(id);
        if (worker == nullptr) {
            worker = create_tracker_worker(id);
        }
        if (worker->is_running()) {
            stop_tracker_worker(id);
        }
        worker->set_dataset(dataset);
        start_tracker_worker(id);
    }
}

void Tracker::on_dataset_cleared_changed(const std::string &id) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (worker != nullptr) {
        stop_tracker_worker(id);
        worker->set_current_frame(0);
    }
}

// Normal handles
void Tracker::on_video_folder_changed(const std::string &text) {
    stop_tracker_workers();
    tracker_workers_.clear();
    tracker_progress_.clear();

    emit tracker_progress_changed(0);
    emit tracker_state_changed(text, false);
}

void Tracker::on_video_path_changed(const std::string &id) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (worker != nullptr) {
        on_progress_changed(id, worker->get_progress());
        emit tracker_state_changed(id, worker->is_running());
    } else {
        on_progress_changed(id, 0);
        emit tracker_state_changed(id, false);
    }
}

void Tracker::on_mask_settings_changed(const MaskConfig &config) {
    config_ = config;
}

void Tracker::on_all_videos_selected_changed(bool value) {
    all_videos_selected_ = value;
}

void Tracker::on_tracker_changed(int index) {
    tracker_type_ = index;
}

void Tracker::on_sample_id_table_changed(const std::string &video_id, const std::vector<std::string> &sample_ids) {
    TrackerWorker *worker = get_tracker_worker(video_id);
    if (worker != nullptr) {
        worker->get_dataset().set_sample_ids(sample_ids);
    }
}

void Tracker::on_progress_changed(const std::string &id, float progress) {
    if (!std::isfinite(progress)) {
        return;
    }

    TrackerWorker *worker = get_tracker_worker(id);
    if (worker != nullptr && progress == 1.0f) {
        worker->stop();
        worker->set_current_frame(0);
        emit tracker_state_changed(id, false);
    }
    // Insert or update the progress of this video.
    tracker_progress_[id] = progress;

    // Calculate the average across ALL registered videos, including videos with 0% progress.
    if (tracker_progress_.empty()) {
        emit tracker_progress_changed(0);
        return;
    }

    float total_progress = 0.0f;
    int active_trackers = 0;

    for (const auto &[tracker_id, tracker_progress] : tracker_progress_) {
        if (tracker_progress <= 0.0f) {
            continue;
        }

        total_progress += tracker_progress;
        ++active_trackers;
    }

    if (active_trackers == 0) {
        emit tracker_progress_changed(0);
        return;
    }

    const float average_progress = total_progress / static_cast<float>(active_trackers);

    emit tracker_progress_changed(static_cast<int>(std::round(average_progress * 100.0f)));
}

void Tracker::on_start_tracking_at_frame_changed(const std::string &id, int index) {
    if (all_videos_selected_) {
        for (const std::unique_ptr<TrackerWorker> &worker : tracker_workers_) {
            worker->set_current_frame(index);
        }
    } else {
        TrackerWorker *worker = get_tracker_worker(id);
        if (worker != nullptr) {
            worker->set_current_frame(index);
        }
    }
}

// Private Functions

void Tracker::start_tracker_worker(const std::string &id) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (!worker->is_running()) {
        if (SimpleTracker *simple_tracker = dynamic_cast<SimpleTracker *>(worker->get_tracker().get())) {
            simple_tracker->set_config(config_);
            simple_tracker->set_first_frame(true);
        }
        worker->start();
    }
    emit tracker_state_changed(id, worker->is_running());
}

void Tracker::stop_tracker_worker(const std::string &id) {
    TrackerWorker *worker = get_tracker_worker(id);
    if (worker->is_running()) {
        worker->stop();
        emit tracker_state_changed(id, worker->is_running());
    }
}

void Tracker::stop_tracker_workers() {
    for (const std::unique_ptr<TrackerWorker> &worker : tracker_workers_) {
        if (worker->is_running()) {
            worker->stop();
            emit tracker_state_changed(worker->get_video_path(), worker->is_running());
        }
    }
}

void Tracker::delete_tracker_worker(const std::string &id) {
    for (auto it = tracker_workers_.begin(); it != tracker_workers_.end(); it++) {
        if ((*it)->get_video_path() == id) {
            tracker_workers_.erase(it);
            return;
        }
    }
}

TrackerWorker *Tracker::get_tracker_worker(const std::string &id) {
    for (const std::unique_ptr<TrackerWorker> &worker : tracker_workers_) {
        if (worker->get_video_path() == id) {
            return worker.get();
        }
    }
    return nullptr;
}

TrackerWorker *Tracker::create_tracker_worker(const std::string &id) {
    tracker_workers_.push_back(std::make_unique<TrackerWorker>(id));

    TrackerWorker *worker = tracker_workers_.back().get();
    connect(worker, &TrackerWorker::progress_changed, this, &Tracker::on_progress_changed);
    connect(worker, &TrackerWorker::coordinate_ready, this, &Tracker::coordinate_ready);

    if (tracker_type_ == 0) {
        worker->set_tracker(std::make_unique<SimpleTracker>(config_));
    } else {
        // TODO add other trackers, this is just a dummy
        worker->set_tracker(std::make_unique<SimpleTracker>(config_));
    }
    return worker;
}