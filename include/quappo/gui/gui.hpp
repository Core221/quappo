#pragma once

#include <cstddef>
#include <map>
#include <opencv2/core.hpp>
#include <string>
#include <vector>

#include <QAbstractItemModel>
#include <QImage>
#include <QObject>

#include "quappo/gui/gui_main.hpp"
#include "quappo/gui/gui_mask.hpp"
#include "quappo/gui/gui_tracker.hpp"
#include "quappo/mask/mask_config.hpp"
#include "quappo/tracker/tracker_config.hpp"

class Gui : public QObject {
    Q_OBJECT

  public:
    explicit Gui(QObject *parent = nullptr);
    ~Gui() override;

    void init(QAbstractItemModel *model);
    void show();

  private:
    GuiMain *gui_main_ = nullptr;
    GuiMask *gui_mask_ = nullptr;
    GuiTracker *gui_tracker_ = nullptr;

    void connect_to_gui_main();
    void connect_to_gui_mask();
    void connect_to_gui_tracker();

  signals:
    // --- GUI MAIN -> Components ---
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

    void video_display_label_right_clicked(const std::string &sample_id, int current_frame, const cv::Point2f &point);

    void sample_id_changed(int index, const std::string &id);
    void sample_added_changed(int index, bool place_right);
    void sample_removed_changed(int index);

    void clear_csv_button_clicked();
    void load_csv_button_clicked(const std::string &text);
    void save_csv_button_clicked(const std::string &text);

    void clear_table_cells_requested(const std::map<std::string, std::vector<int>> &frames);
    void start_tracking_at_frame_requested(const std::string &video_id, int starting_frame);
    void start_tracking_from_clicked(const std::string &id, int index);
    void make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);

    // --- GUI MASK -> Components ---
    void mask_settings_changed(const MaskConfig &config);
    void pipette_button_clicked();

    // --- GUI TRACKER -> Components ---
    void tracker_settings_changed(const TrackerConfig &config);
    void calibration_line_requested();
    void line_tool_requested();

    // --- COMPONENTS -> Sub-GUIs ---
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
    void tracker_settings_requested();
    void tracker_state_changed(const std::string &id, bool value);
    void video_player_state_changed(bool state);
    void missing_data_count_changed(std::size_t count);

  private slots:
    void on_mask_settings_button_clicked();
    void on_tracker_settings_button_clicked();

  public slots:
    void on_window_appearance_style_changed(const std::string &style);
    void on_calibration_distance_measured(double pixel_distance);
    void on_assignment_distance_measured(double pixel_distance);
};
