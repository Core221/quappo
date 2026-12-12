#pragma once

#include <atomic>
#include <iostream>
#include <map>
#include <string>
#include <vector>


#include <QObject>
#include <QThread>

#include "quappo/mask/mask.hpp"
#include "quappo/table/dataset.hpp"
#include "quappo/tracker/base_tracker.hpp"
#include "quappo/tracker/simple_tracker.hpp"
#include "quappo/video_reader.hpp"


class TrackerWorker : public QObject {
    Q_OBJECT

  public:
    explicit TrackerWorker(const std::string &video_path, QObject *parent = nullptr);
    ~TrackerWorker() override;

    void start();
    void stop();

    const std::unique_ptr<BaseTracker> &get_tracker() const;
    void set_tracker(std::unique_ptr<BaseTracker> tracker);

    std::string get_video_path() const;
    void set_video_path(const std::string &video_path);

    Dataset get_dataset() const;
    void set_dataset(const Dataset &dataset);

    size_t get_current_frame();
    void set_current_frame(size_t index);

    float get_progress();
    void set_progress(float index);

    bool is_running() const;

  private:
    std::string video_path_;
    Dataset dataset_;
    std::unique_ptr<BaseTracker> tracker_;
    std::unique_ptr<VideoReader> video_reader_;
    QThread *thread_;
    std::atomic_bool is_running_;
    float progress_;
    size_t current_frame_;

    void run();

  signals:
    void coordinate_ready(const std::string &video_id, int frame,
                          const std::map<std::string, cv::Point2f> &coordinates);
    void progress_changed(const std::string &video_id, float progress);
};
