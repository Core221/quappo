#pragma once

#include <QObject>
#include <QApplication>
#include <QPointF>

#include "quappo/gui/gui.hpp"
#include "quappo/video_player.hpp"
#include "quappo/mask.hpp"
#include "quappo/tracker.hpp"
#include "quappo/table.hpp"


class Main : public QObject
{
    Q_OBJECT

public:
    explicit Main(QObject* parent = nullptr);
    ~Main();

signals:
    //OTHER
    void seek_frame(int value);

    //GUI MAIN
    void video_folder_changed(const QString& text);
    void video_path_changed(const QString& text);
    void all_videos_selected_changed(bool value);
    void reset_button_clicked();
    void skip_frames(int value);
    void play_pause_button_clicked();
    void playback_speed_changed(double value);
    void skip_to_missing_frame_button_clicked();
    void start_stop_tracker_button_clicked();
    void tracker_changed(int index);
    void tail_changed(int value);
    void show_all_button_clicked();
    void video_display_label_right_clicked(const QString& sample_id, const int current_frame, const QPointF& point);

    //GUI MASK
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
    void background_image_value_changed(const QString& value);
    void background_frame_value_changed(int value);
    void pipette_button_clicked();
    void rectangle_button_clicked();  

    // Components
    void tracker_requests_mask(const QImage& image);
    void coordinate_ready(const QPointF& coordinate);

    void current_frame_changed(int value);
    void current_time_changed(double value);
    void fps_changed(double value);
    void total_time_changed(double value);
    void total_frames_changed(int value);
    void video_frame_ready(const QImage& image);
    void mask_frame_ready(const QImage& image);
    void tracker_progress_changed(int value);

    void clear_csv_button_changed();
    void load_csv_button_changed(const QString& text);
    void save_csv_button_changed(const QString& text);
    void save_csv_status_changed(bool value);
    void skip_to_missing_frame(const QString& sample_id, int frame);

    void clear_table_cells_changed(const QHash<QString, std::vector<int>>& frames);
    void mask_settings_changed();
    void mask_settings_requested();

private:
    Gui* gui_;
    VideoPlayer* video_player_;
    Mask* mask_;
    Tracker* tracker_;
    Table* table_;


    void connect_gui_to_video_player();
    void connect_gui_to_mask();
    void connect_gui_to_tracker();
    void connect_gui_to_table();
    void connect_components();

};
