#pragma once

#include <map>
#include <opencv2/opencv.hpp>
#include <string>

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QObject>
#include <QRegularExpression>

#include "quappo/gui/gui_main.hpp"
#include "quappo/gui/gui_mask.hpp"
#include "quappo/gui/gui_tracker.hpp"

class Gui : public QObject {
    Q_OBJECT

  public:
    explicit Gui(QObject *parent = nullptr);
    void init(QAbstractItemModel *model);
    void show();

  private:
    GuiMain *gui_main_;
    GuiMask *gui_mask_;
    GuiTracker *gui_tracker_;

    void connect_to_gui_mask();
    void connect_to_gui_main();
    void connect_to_gui_tracker();

  signals:

    // GUI MAIN
    void video_folder_changed(const std::string &text);
    void video_path_changed(const std::string &text);
    void all_videos_selected_changed(bool value);
    void reset_button_clicked();
    void skip_frames(int value);
    void seek_frame(int value);
    void play_pause_button_clicked();
    void playback_speed_changed(double value);
    void skip_to_missing_frame_button_clicked(int current_frame);
    void start_stop_tracker_button_clicked(const std::string &text);
    void tracker_changed(int index);
    void tail_changed(int value);
    void show_all_button_clicked();
    void video_display_label_right_clicked(const std::string &sample_id, const int current_frame, const cv::Point2f &point);
    void sample_id_changed(int index, const std::string &id);
    void clear_csv_button_changed();
    void load_csv_button_changed(const std::string &text);
    void save_csv_button_changed(const std::string &text);
    void clear_table_cells_changed(const std::map<std::string, std::vector<int>> &frames);
    void start_tracking_at_frame_changed(const std::string &video_id, int starting_frame);
    void start_tracking_from_clicked(const std::string &id, int index);
    void make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);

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

    // COMPONENTS
    void current_frame_changed(int value);
    void current_time_changed(double value);
    void total_time_changed(double value);
    void total_frames_changed(int value);
    void video_frame_ready(const QImage &image);
    void mask_frame_ready(const QImage &image);
    void tracker_progress_changed(int value);
    void save_csv_status_changed(bool value);
    void skip_to_missing_frame(const std::string &sample_id, int frame);
    void mask_settings_requested();
    void tracker_state_changed(const std::string &id, bool value);
    void video_player_state_changed(bool state);

    void sample_added_changed(int index, bool place_right);
    void sample_removed_changed(int index);
    void missing_data_count_changed(std::size_t count);

  private slots:
    void on_mask_settings_button_clicked();
    void on_tracker_settings_button_clicked();

  public slots:
    void on_window_appearance_style_changed(const std::string &style);
};
