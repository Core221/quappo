#include "quappo/video_player.hpp"

VideoPlayer::VideoPlayer(const MaskConfig &config, QObject *parent)
    : QObject(parent), playback_timer_(new QTimer(this)), video_reader_(new VideoReader(this)),
      mask_creator_(config), current_frame_(0), current_time_(0.0), total_frames_(0),
      total_time_(0.0), tail_length_(0), fps_(0.0), speed_(1.0), accumulated_frames_(0.0),
      video_width_(0), video_height_(0), is_playing_(false), next_frame_time_(0.0),
      read_next_frame_(true) {
    connect(playback_timer_, &QTimer::timeout, this, &VideoPlayer::playback_step);
    playback_timer_->setInterval(1);
}

void VideoPlayer::load_next_frame(cv::Mat frame) {
    video_frame_ = QImage(frame.data, frame.cols, frame.rows, static_cast<int>(frame.step),
                          QImage::Format_BGR888)
                       .copy();
    cv::Mat mask = mask_creator_.process(frame);
    mask_frame_ = QImage(mask.data, mask.cols, mask.rows, static_cast<int>(mask.step),
                         QImage::Format_Grayscale8)
                      .copy();
}

void VideoPlayer::playback_step() {
    const qint64 elapsed_ms = playback_clock_.elapsed();
    const double frame_interval = 1000.0 / fps_;

    if (read_next_frame_) {
        read_next_frame_ = false;
        if (speed_ >= 1) {
            accumulated_frames_ += speed_ - 1;
            int frames_to_skip = static_cast<int>(accumulated_frames_);
            accumulated_frames_ -= frames_to_skip;
            for (int i = 0; i < frames_to_skip; i++) // the skip frames
            {
                if (current_frame_ < total_frames_ - 2) {
                    video_reader_->skip_frame();
                    current_frame_++;
                }
            }
        }
        if (current_frame_ < total_frames_ - 1) {
            load_next_frame(video_reader_->get_next_frame());
            emit coordinates_requested(current_frame_, tail_length_);
            current_frame_++;
        } else {
            is_playing_ = false;
            playback_timer_->stop();
            emit_status();
        }
    }
    // Wait for time to publish frame
    if (elapsed_ms < next_frame_time_) {
        return;
    }
    emit video_frame_ready(video_frame_);
    emit mask_frame_ready(mask_frame_);

    if (speed_ >= 1) { // Case speed up but we skip frames so publish with normal fps
        next_frame_time_ += frame_interval;
    } else { // Case slow down
        next_frame_time_ += frame_interval / speed_;
    }

    read_next_frame_ = true;
    current_time_ = current_frame_ / fps_;
    emit current_frame_changed(current_frame_);
    emit current_time_changed(current_time_);
}

void VideoPlayer::on_video_path_changed(const std::string &text) {
    bool success = video_reader_->load_video(text);
    if (success) {
        // Load video informations
        total_frames_ = video_reader_->get_total_frames();
        total_time_ = video_reader_->get_total_time();
        fps_ = video_reader_->get_fps();
        video_width_ = video_reader_->get_video_width();
        video_height_ = video_reader_->get_video_height();

        is_playing_ = false;
        playback_timer_->stop();
        load_next_frame(video_reader_->seek_frame(0));

        current_frame_ = 0;
        current_time_ = 0.0;

        tail_length_ = std::min(tail_length_, total_frames_);
        emit_status();
        emit total_frames_changed(total_frames_);
        emit total_time_changed(total_time_);
        emit fps_changed(fps_);

    } else {
        std::cout << "Video couldn't be loaded" << std::endl;
    }
}

void VideoPlayer::on_seek_frame(int value) {
    if (!video_reader_->is_loaded()) {
        return;
    }
    if (value >= 0 && value < total_frames_) {
        load_next_frame(video_reader_->seek_frame(value));
        current_frame_ = value;
        current_time_ = value / fps_;
    }

    if (!is_playing_) {
        emit coordinates_requested(current_frame_, tail_length_);
        emit_status();
    }
}

void VideoPlayer::on_reset_button_clicked() {
    if (!video_reader_->is_loaded()) {
        return;
    }
    is_playing_ = false;
    playback_timer_->stop();
    load_next_frame(video_reader_->seek_frame(0));
    current_frame_ = 0;
    current_time_ = 0.0;
    if (!is_playing_) {
        emit coordinates_requested(current_frame_, tail_length_);
        emit_status();
    }
}

void VideoPlayer::on_skip_frames(int value) {
    if (!video_reader_->is_loaded()) {
        return;
    }
    if (value + current_frame_ > total_frames_ - 1) {
        load_next_frame(video_reader_->seek_frame(total_frames_ - 1));
        current_frame_ = total_frames_ - 1;
    } else if (value + current_frame_ < 0) {
        load_next_frame(video_reader_->seek_frame(0));
        current_frame_ = 0;
    } else {
        load_next_frame(video_reader_->seek_frame(value + current_frame_));
        current_frame_ = value + current_frame_;
    }

    current_time_ = static_cast<double>(current_frame_) / fps_;

    if (!is_playing_) {
        emit coordinates_requested(current_frame_, tail_length_);
        emit_status();
    }
}

void VideoPlayer::emit_status() {
    emit video_player_state_changed(is_playing_);
    emit video_frame_ready(video_frame_);
    emit mask_frame_ready(mask_frame_);
    emit current_frame_changed(current_frame_);
    emit current_time_changed(current_time_);
}

void VideoPlayer::on_play_pause_button_clicked() {
    if (!video_reader_->is_loaded()) {
        return;
    }
    if (!is_playing_) {
        is_playing_ = true;
        next_frame_time_ = 0.0;
        if (current_frame_ == total_frames_ - 1) {
            load_next_frame(video_reader_->seek_frame(0));
            current_frame_ = 0;
        }

        playback_clock_.restart();
        playback_timer_->start();
    } else {
        is_playing_ = false;
        playback_timer_->stop();
    }
    emit video_player_state_changed(is_playing_);
}

void VideoPlayer::on_playback_speed_changed(double value) {
    if (!std::isfinite(value) || value <= 0.0) {
        return;
    }
    speed_ = value;
}

void VideoPlayer::on_pipette_button_clicked() {}

void VideoPlayer::on_rectangle_button_clicked() {}

void VideoPlayer::on_tail_changed(int value) {
    set_tail_length(value);
    if (!is_playing_ && video_reader_->is_loaded()) {
        load_next_frame(video_reader_->seek_frame(current_frame_));
        emit coordinates_requested(current_frame_, tail_length_);
    }
}

void VideoPlayer::on_show_all_button_clicked() {
    tail_length_ = total_frames_;
    emit tail_changed(total_frames_);
}

void VideoPlayer::on_coordinates_ready(
    const std::map<std::string, std::vector<QPointF>> &coordinates) {
    if (video_frame_.isNull()) {
        return;
    }

    QPainter painter(&video_frame_);
    int color_index = 0;
    for (const auto &[id, points] : coordinates) {
        if (points.empty()) {
            continue;
        }
        const int hue = (color_index * 137) % 360;
        QColor color = QColor::fromHsv(hue, 255, 255);

        painter.setPen(QPen(color, 3));

        painter.drawPoints(points.data(), static_cast<int>(points.size()));
        painter.drawPolyline(points.data(), static_cast<int>(points.size()));

        color_index++;
    }

    if (!is_playing_) {
        emit video_frame_ready(video_frame_);
    }
}

void VideoPlayer::on_mask_settings_changed(const MaskConfig &config) {
    mask_creator_.set_config(config);

    if (!is_playing_ && video_reader_->is_loaded()) {
        cv::Mat frame(video_frame_.height(), video_frame_.width(), CV_8UC3,
                      const_cast<uchar *>(video_frame_.bits()), video_frame_.bytesPerLine());
        cv::Mat mask = mask_creator_.process(frame);
        mask_frame_ = QImage(mask.data, mask.cols, mask.rows, static_cast<int>(mask.step),
                             QImage::Format_Grayscale8)
                          .copy();
        emit mask_frame_ready(mask_frame_);
    }
}

void VideoPlayer::on_load_csv_button_changed() {
    if (!is_playing_ && video_reader_->is_loaded()) {
        load_next_frame(video_reader_->seek_frame(current_frame_));
        emit coordinates_requested(current_frame_, tail_length_);
    }
}

double VideoPlayer::get_playback_speed() const {
    return speed_;
}

int VideoPlayer::get_tail_length() const {
    return tail_length_;
}

int VideoPlayer::get_current_frame() const {
    return current_frame_;
}

void VideoPlayer::set_tail_length(int length) {
    tail_length_ = std::max(0, length);
}