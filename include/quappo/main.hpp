#pragma once

#include <iostream>
#include <map>
#include <numeric>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>


#include <QApplication>
#include <QDataStream>
#include <QObject>
#include <QSettings>

#include "quappo/gui/gui.hpp"
#include "quappo/gui/splash_screen.hpp"
#include "quappo/mask/mask.hpp"
#include "quappo/mask/mask_config.hpp"
#include "quappo/table/table.hpp"
#include "quappo/tracker/tracker.hpp"
#include "quappo/video_player.hpp"

class Main : public QObject {
    Q_OBJECT

  public:
    explicit Main(QObject *parent = nullptr);
    ~Main();

  signals:
    // OTHER
    void seek_frame(int value);

    // GUI MAIN
    void video_folder_changed(const std::string &text);
    void video_path_changed(const std::string &text);
    void all_videos_selected_changed(bool value);
    void reset_button_clicked();
    void skip_frames(int value);
    void play_pause_button_clicked();
    void playback_speed_changed(double value);
    void skip_to_missing_frame_button_clicked();
    void start_stop_tracker_button_clicked(const std::string &text);
    void tracker_changed(int index);
    void tail_changed(int value);
    void show_all_button_clicked();
    void video_display_label_right_clicked(const std::string &sample_id, const int current_frame,
                                           const cv::Point2f &point);
    void start_tracking_at_frame_changed(std::string video_id, int starting_frame);
    void start_tracking_from_clicked(const std::string &id, int index);

    // GUI MASK
    void hue_min_changed(int value);
    void hue_max_changed(int value);
    void saturation_min_changed(int value);
    void saturation_max_changed(int value);
    void value_min_changed(int value);
    void value_max_changed(int value);
    void median_filter_selected_changed(bool value);
    void median_filter_value_changed(int value);
    void gaussian_filter_selected_changed(bool value);
    void gaussian_filter_value_changed(int value);
    void opening_selected_changed(bool value);
    void opening_value_changed(int value);
    void closing_selected_changed(bool value);
    void closing_value_changed(int value);
    void size_selected_changed(bool value);
    void size_height_value_changed(int value);
    void size_width_value_changed(int value);
    void size_tolerance_value_changed(int value);
    void background_mode_changed(int mode);
    void background_image_value_changed(const std::string &value);
    void background_frame_value_changed(int value);
    void pipette_button_clicked();
    void rectangle_button_clicked();

    // Components
    void coordinate_ready(const std::string &video_id, int frame,
                          const std::map<std::string, cv::Point2f> &coordinates);

    void current_frame_changed(int value);
    void current_time_changed(double value);
    void fps_changed(double value);
    void total_time_changed(double value);
    void total_frames_changed(int value);
    void video_frame_ready(const QImage &image);
    void mask_frame_ready(const QImage &image);
    void tracker_progress_changed(int value);

    void clear_csv_button_changed();
    void load_csv_button_changed(const std::string &text);
    void save_csv_button_changed(const std::string &text);
    void save_csv_status_changed(bool value);
    void skip_to_missing_frame(const std::string &sample_id, int frame);

    void clear_table_cells_changed(const std::map<std::string, std::vector<int>> &frames);
    void mask_settings_changed(const MaskConfig &config);
    void mask_settings_requested();
    void sample_id_table_changed(const std::string &video_id,
                                 const std::vector<std::string> &sample_id);
    void tracker_state_changed(const std::string &id, bool value);

    void tracker_request_datasets_changed();
    void tracker_request_dataset_changed(const std::string &id);
    void table_datasets_to_tracker_changed(const std::vector<Dataset> &datasets);
    void table_dataset_to_tracker_changed(const std::string &id, const Dataset *dataset);
    void dataset_cleared_changed(const std::string &id);
    void make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);
    void missing_data_count_changed(std::size_t count);

  private:
    Gui *gui_;
    VideoPlayer *video_player_;
    Mask *mask_;
    MaskConfig mask_config_;
    Tracker *tracker_;
    Table *table_;
    SplashScreen *splash_;

    void connect_gui_to_video_player();
    void connect_gui_to_mask();
    void connect_gui_to_tracker();
    void connect_gui_to_table();
    void connect_components();
};
