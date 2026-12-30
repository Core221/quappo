#pragma once

#include <cstddef>
#include <map>
#include <opencv2/core.hpp>
#include <string>
#include <vector>

#include <QAbstractItemModel>
#include <QCloseEvent>
#include <QElapsedTimer>
#include <QImage>
#include <QKeyEvent>
#include <QMainWindow>
#include <QPointF>
#include <QSplitter>

#include "quappo/gui/current_frame_delegate.hpp"

QT_BEGIN_NAMESPACE
namespace Ui {
class GuiMain;
}
QT_END_NAMESPACE

class GuiMain : public QMainWindow {
    Q_OBJECT

  public:
    explicit GuiMain(QWidget *parent = nullptr);
    ~GuiMain() override;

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

    void video_display_label_right_clicked(const std::string &sample_id, int current_frame, const cv::Point2f &point);

    void sample_id_changed(int index, const std::string &id);
    void clear_csv_button_clicked();
    void load_csv_button_clicked(const std::string &text);
    void save_csv_button_clicked(const std::string &text);

    void clear_table_cells_requested(const std::map<std::string, std::vector<int>> &frames);
    void start_tracking_at_frame_requested(const std::string &video_id, int starting_frame);
    void start_tracking_from_clicked(const std::string &id, int index);
    void make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames);

    void window_appearance_style_changed(const std::string &style);

    void sample_added_changed(int index, bool place_right);
    void sample_removed_changed(int index);

  public slots:
    void on_current_frame_changed(int value);
    void on_current_time_changed(double value);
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

  private:
    Ui::GuiMain *ui;
    QSplitter *main_splitter_ = nullptr;
    QSplitter *right_splitter_ = nullptr;
    QElapsedTimer fps_clock_;
    QElapsedTimer slider_clock_;
    int fps_frame_count_ = 0;
    int current_frame_ = 0;
    std::string theme_;
    CurrentFrameDelegate *current_frame_delegate_ = nullptr;

    void init_splitters();
    void init_menu_actions();
    void init_zoom_labels();
    void init_theme_actions();
    void init_editable_header();

    void find_videos();
    void save_settings();
    void load_settings();
    void clear_cells();
    std::map<std::string, std::vector<int>> selected_sample_frames() const;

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
    void on_video_display_label_right_clicked(int index_id, const QPointF &point);
    void on_start_tracking_at_frame_edit_textChanged(const QString &text);
    void show_table_context_menu(const QPoint &pos);
    void on_sample_id_changed(int index, const QString &id);
};
