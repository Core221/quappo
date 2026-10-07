#pragma once

#include <QObject>
#include <opencv2/opencv.hpp>
#include <QImage>
#include <algorithm>


enum class BackgroundMode
    {
        None,
        Image,
        Frame
    };

class Mask : public QObject
{
    Q_OBJECT

public:
    explicit Mask(QObject* parent = nullptr);
    ~Mask();
    void init();

signals:
    void mask_to_tracker(const QImage& image);
    void mask_to_video_player(const QImage& image);
    void mask_settings_changed();
    void mask_settings_requested();

public slots:

    void on_hue_min_changed(int value);
    void on_hue_max_changed(int value);
    void on_saturation_min_changed(int value);
    void on_saturation_max_changed(int value);
    void on_value_min_changed(int value);
    void on_value_max_changed(int value);
    void on_median_filter_selected_changed(bool value);
    void on_median_filter_value_changed(int value);
    void on_gaussian_filter_selected_changed(bool value);
    void on_gaussian_filter_value_changed(int value);
    void on_opening_selected_changed(bool value);
    void on_opening_value_changed(int value);
    void on_closing_selected_changed(bool value);
    void on_closing_value_changed(int value);
    void on_size_selected_changed(bool value);
    void on_size_height_value_changed(int value);
    void on_size_width_value_changed(int value);
    void on_size_tolerance_value_changed(int value);
    void on_background_mode_changed(int mode);
    void on_background_image_value_changed(const QString& value);
    void on_background_frame_value_changed(int value);

    void on_tracker_requests_mask(const QImage& image);
    void on_video_player_requests_mask(const QImage& image);
    
private:
    int hue_min_;
    int hue_max_;

    int saturation_min_;
    int saturation_max_;

    int value_min_;
    int value_max_;

    bool median_filter_enabled_;
    int median_filter_size_;

    bool gaussian_filter_enabled_;
    int gaussian_filter_size_;

    bool opening_enabled_;
    int opening_size_;

    bool closing_enabled_;
    int closing_size_;

    bool size_filter_enabled_;
    int size_width_;
    int size_height_;
    int size_tolerance_;

    BackgroundMode background_mode_;
    QString background_image_path_;
    int background_frame_;

    QImage process_image(const QImage& image);
    cv::Mat create_hsv_mask(const cv::Mat& image);
    void apply_median_filter(cv::Mat& image);
    void apply_gaussian_filter(cv::Mat& image);
    void apply_opening(cv::Mat& image);
    void apply_closing(cv::Mat& image);
    void apply_size_filter(cv::Mat& image);
    void subtract_background(cv::Mat& image);

};
