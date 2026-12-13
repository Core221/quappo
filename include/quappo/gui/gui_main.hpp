#pragma once

#include <QAction>
#include <QCloseEvent>
#include <QDir>
#include <QElapsedTimer>
#include <QFileDialog>
#include <QFileInfo>
#include <QMainWindow>
#include <QMenu>
#include <QMessageBox>
#include <QPointF>
#include <QSettings>
#include <QTextEdit>

#include "quappo/gui/current_frame_delegate.hpp"
#include "quappo/gui/editable_header.hpp"
#include "ui_gui_main.h"
#include <opencv2/core.hpp>

QT_BEGIN_NAMESPACE

namespace Ui {
class GuiMain;
}

QT_END_NAMESPACE

class GuiMain : public QMainWindow {
    Q_OBJECT

  public:
    explicit GuiMain(QWidget *parent = nullptr);
    ~GuiMain();
    void init_table_view(QAbstractItemModel *model);
    void init_video_path();
    void init_tail_length();
    void init_all_videos_checkbox();
    void set_current_frame_color(const QColor &color);

  protected:
    void closeEvent(QCloseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

  signals:
    void video_folder_changed(const std::string &text);
    void video_path_changed(const std::string &text);
    void all_videos_selected_changed(bool value);

    void reset_button_clicked();
    void skip_frames(int value);
    void seek_frame(int value);
    void play_pause_button_clicked();
    void playback_speed_changed(double value);

    void mask_settings_button_clicked();
    void tracker_settings_button_clicked();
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

    void window_appearance_style_changed(const std::string &style);

    void sample_added_changed(int index, bool place_right);
    void sample_removed_changed(int index);

  private:
    Ui::GuiMain *ui;
    QElapsedTimer fps_clock_;
    QElapsedTimer slider_clock_;
    int fps_frame_count_;
    std::string theme_;
    CurrentFrameDelegate *current_frame_delegate_;

    void init_zoom_labels();

    void find_videos();
    void save_settings();
    void load_settings();
    void init_editable_header();
    void clear_cells();

  private slots:
    void on_video_folder_edit_editingFinished();
    void on_browse_button_clicked();
    void on_video_combo_box_currentIndexChanged(int index);
    void on_all_videos_checkbox_stateChanged(int state);
    void on_reset_button_clicked();
    void on_skip_backward_button_clicked();
    void on_previous_frame_button_clicked();
    void on_play_pause_button_clicked();
    void on_next_frame_button_clicked();
    void on_skip_forward_button_clicked();
    void on_playback_speed_combo_box_currentIndexChanged(int index);
    void on_position_slider_valueChanged(int value);
    void on_position_slider_sliderReleased();
    void on_mask_settings_button_clicked();
    void on_tracker_settings_button_clicked();
    void on_clear_csv_button_clicked();
    void on_load_csv_button_clicked();
    void on_save_csv_button_clicked();
    void on_skip_to_missing_frame_button_clicked();
    void on_start_stop_tracker_button_clicked();
    void on_tracker_combo_box_currentIndexChanged(int index);
    void on_tail_edit_editingFinished();
    void on_show_all_button_clicked();
    void on_table_view_clicked(const QModelIndex &index);
    void on_video_display_label_right_clicked(const int index_id, const QPointF &point);
    void on_start_tracking_at_frame_edit_textChanged(const QString &text);
    void show_table_context_menu(const QPoint &pos);

    void on_sample_id_changed(int index, const QString &id);

    void on_midnight_purple_action_triggered();
    void on_graphite_orange_action_triggered();
    void on_crimson_obsidian_action_triggered();
    void on_obsidian_violet_action_triggered();
    void on_midnight_ocean_action_triggered();
    void on_emerald_noir_action_triggered();
    void on_graphite_pro_action_triggered();
    void on_rosewood_action_triggered();
    void on_arctic_silver_action_triggered();
    void on_amber_noir_action_triggered();
    void on_cyberpunk_neon_action_triggered();
    void on_sage_stone_action_triggered();
    void on_nordic_frost_action_triggered();
    void on_ruby_dark_action_triggered();
    void on_sapphire_action_triggered();
    void on_copper_luxe_action_triggered();
    void on_monochrome_action_triggered();
    void on_lavender_mist_action_triggered();
    void on_midnight_teal_action_triggered();
    void on_sunset_ember_action_triggered();
    void on_amethyst_night_action_triggered();
    void on_alpine_mint_action_triggered();
    void on_champagne_noir_action_triggered();

  public slots:
    void on_current_frame_changed(int value);
    void on_current_time_changed(double value);
    // void on_fps_changed(double value);
    void on_total_time_changed(double value);
    void on_total_frames_changed(int value);
    void on_video_frame_ready(const QImage &image);
    void on_mask_frame_ready(const QImage &image);
    void on_tracker_progress_changed(int value);
    void on_save_csv_status_changed(bool value);
    void on_skip_to_missing_frame(const std::string &sample_id, int frame);
    void on_tracker_state_changed(const std::string &id, bool value);
    void on_tail_changed(int value);
    void on_video_player_state_changed(bool state);
    void on_missing_data_count_changed(std::size_t count);
};
