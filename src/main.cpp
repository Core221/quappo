#include "quappo/main.hpp"

Main::Main(QObject *parent) : QObject(parent) {
    gui_ = new Gui(this);
    mask_ = new Mask(mask_config_, this);
    video_player_ = new VideoPlayer(mask_config_, this);
    tracker_ = new Tracker(this);
    table_ = new Table(this);

    connect_gui_to_table();
    connect_gui_to_mask();
    connect_gui_to_tracker();
    connect_components();
    connect_gui_to_video_player();

    gui_->init(table_);
    mask_->init();

    /*splash_ = new SplashScreen();

     connect(splash_, &SplashScreen::finished, this, [this]() {
         gui_->show();
         splash_->close();
         splash_->deleteLater();
         splash_ = nullptr;
     });

     splash_->resize(800, 450);
     splash_->show();
     splash_->raise();
     splash_->activateWindow();*/
    gui_->show();
}

Main::~Main() {}

void Main::connect_components() {
    connect(tracker_, &Tracker::coordinate_ready, table_, &Table::on_coordinate_ready);
    connect(tracker_, &Tracker::tracker_request_dataset_changed, table_,
            &Table::on_tracker_request_dataset_changed);
    connect(tracker_, &Tracker::tracker_request_datasets_changed, table_,
            &Table::on_tracker_request_datasets_changed);
    connect(video_player_, &VideoPlayer::coordinates_requested, table_,
            &Table::on_coordinates_requested);
    connect(table_, &Table::coordinates_ready, video_player_, &VideoPlayer::on_coordinates_ready);
    connect(video_player_, &VideoPlayer::current_frame_changed, gui_, &Gui::current_frame_changed);
    connect(video_player_, &VideoPlayer::current_time_changed, gui_, &Gui::current_time_changed);
    connect(video_player_, &VideoPlayer::total_time_changed, gui_, &Gui::total_time_changed);
    connect(video_player_, &VideoPlayer::total_frames_changed, gui_, &Gui::total_frames_changed);
    connect(video_player_, &VideoPlayer::video_frame_ready, gui_, &Gui::video_frame_ready,
            Qt::QueuedConnection);
    connect(video_player_, &VideoPlayer::mask_frame_ready, gui_, &Gui::mask_frame_ready);
    connect(tracker_, &Tracker::tracker_progress_changed, gui_, &Gui::tracker_progress_changed);
    connect(tracker_, &Tracker::tracker_state_changed, gui_, &Gui::tracker_state_changed);
    connect(table_, &Table::seek_frame, video_player_, &VideoPlayer::on_seek_frame);
    connect(table_, &Table::save_csv_status_changed, gui_, &Gui::save_csv_status_changed);
    connect(video_player_, &VideoPlayer::fps_changed, table_, &Table::on_fps_changed);
    connect(video_player_, &VideoPlayer::total_frames_changed, table_,
            &Table::on_total_frames_changed);
    connect(table_, &Table::skip_to_missing_frame, gui_, &Gui::skip_to_missing_frame);
    connect(mask_, &Mask::mask_settings_changed, video_player_,
            &VideoPlayer::on_mask_settings_changed);
    connect(mask_, &Mask::mask_settings_requested, gui_, &Gui::mask_settings_requested);
    connect(table_, &Table::sample_id_table_changed, tracker_,
            &Tracker::on_sample_id_table_changed);
    connect(table_, &Table::table_datasets_to_tracker_changed, tracker_,
            &Tracker::on_table_datasets_to_tracker_changed);
    connect(table_, &Table::dataset_cleared_changed, tracker_,
            &Tracker::on_dataset_cleared_changed);
    connect(video_player_, &VideoPlayer::tail_changed, gui_, &Gui::tail_changed);
    connect(mask_, &Mask::mask_settings_changed, tracker_, &Tracker::on_mask_settings_changed);
    connect(video_player_, &VideoPlayer::video_player_state_changed, gui_,
            &Gui::video_player_state_changed);

    connect(table_, &Table::missing_data_count_changed, gui_, &Gui::missing_data_count_changed);
}

void Main::connect_gui_to_video_player() {
    connect(gui_, &Gui::seek_frame, video_player_, &VideoPlayer::on_seek_frame);
    connect(gui_, &Gui::reset_button_clicked, video_player_, &VideoPlayer::on_reset_button_clicked);
    connect(gui_, &Gui::skip_frames, video_player_, &VideoPlayer::on_skip_frames);
    connect(gui_, &Gui::play_pause_button_clicked, video_player_,
            &VideoPlayer::on_play_pause_button_clicked);
    connect(gui_, &Gui::playback_speed_changed, video_player_,
            &VideoPlayer::on_playback_speed_changed);
    connect(gui_, &Gui::pipette_button_clicked, video_player_,
            &VideoPlayer::on_pipette_button_clicked);
    connect(gui_, &Gui::rectangle_button_clicked, video_player_,
            &VideoPlayer::on_rectangle_button_clicked);
    connect(gui_, &Gui::tail_changed, video_player_, &VideoPlayer::on_tail_changed);
    connect(gui_, &Gui::show_all_button_clicked, video_player_,
            &VideoPlayer::on_show_all_button_clicked);
    connect(gui_, &Gui::video_path_changed, video_player_, &VideoPlayer::on_video_path_changed);
    connect(gui_, &Gui::load_csv_button_changed, video_player_,
            &VideoPlayer::on_load_csv_button_changed);
}

void Main::connect_gui_to_mask() {
    connect(gui_, &Gui::hue_min_changed, mask_, &Mask::on_hue_min_changed);
    connect(gui_, &Gui::hue_max_changed, mask_, &Mask::on_hue_max_changed);
    connect(gui_, &Gui::saturation_min_changed, mask_, &Mask::on_saturation_min_changed);
    connect(gui_, &Gui::saturation_max_changed, mask_, &Mask::on_saturation_max_changed);
    connect(gui_, &Gui::value_min_changed, mask_, &Mask::on_value_min_changed);
    connect(gui_, &Gui::value_max_changed, mask_, &Mask::on_value_max_changed);
    connect(gui_, &Gui::median_filter_selected_changed, mask_,
            &Mask::on_median_filter_selected_changed);
    connect(gui_, &Gui::median_filter_value_changed, mask_, &Mask::on_median_filter_value_changed);
    connect(gui_, &Gui::gaussian_filter_selected_changed, mask_,
            &Mask::on_gaussian_filter_selected_changed);
    connect(gui_, &Gui::gaussian_filter_value_changed, mask_,
            &Mask::on_gaussian_filter_value_changed);
    connect(gui_, &Gui::opening_selected_changed, mask_, &Mask::on_opening_selected_changed);
    connect(gui_, &Gui::opening_value_changed, mask_, &Mask::on_opening_value_changed);
    connect(gui_, &Gui::closing_selected_changed, mask_, &Mask::on_closing_selected_changed);
    connect(gui_, &Gui::closing_value_changed, mask_, &Mask::on_closing_value_changed);
    connect(gui_, &Gui::size_selected_changed, mask_, &Mask::on_size_selected_changed);
    connect(gui_, &Gui::size_height_value_changed, mask_, &Mask::on_size_height_value_changed);
    connect(gui_, &Gui::size_width_value_changed, mask_, &Mask::on_size_width_value_changed);
    connect(gui_, &Gui::size_tolerance_value_changed, mask_,
            &Mask::on_size_tolerance_value_changed);
    connect(gui_, &Gui::background_mode_changed, mask_, &Mask::on_background_mode_changed);
    connect(gui_, &Gui::background_image_value_changed, mask_,
            &Mask::on_background_image_value_changed);
    connect(gui_, &Gui::background_frame_value_changed, mask_,
            &Mask::on_background_frame_value_changed);
}

void Main::connect_gui_to_tracker() {
    connect(gui_, &Gui::video_folder_changed, tracker_, &Tracker::on_video_folder_changed);
    connect(gui_, &Gui::video_path_changed, tracker_, &Tracker::on_video_path_changed);
    connect(gui_, &Gui::all_videos_selected_changed, tracker_,
            &Tracker::on_all_videos_selected_changed);
    connect(gui_, &Gui::start_stop_tracker_button_clicked, tracker_,
            &Tracker::on_start_stop_tracker_button_clicked);
    connect(gui_, &Gui::tracker_changed, tracker_, &Tracker::on_tracker_changed);
    connect(gui_, &Gui::start_tracking_at_frame_changed, tracker_,
            &Tracker::on_start_tracking_at_frame_changed);
    connect(gui_, &Gui::start_tracking_from_clicked, tracker_,
            &Tracker::on_start_tracking_from_clicked);
}
void Main::connect_gui_to_table() {
    connect(gui_, &Gui::video_folder_changed, table_, &Table::on_video_folder_changed);
    connect(gui_, &Gui::video_path_changed, table_, &Table::on_video_path_changed);
    connect(gui_, &Gui::skip_to_missing_frame_button_clicked, table_,
            &Table::on_skip_to_missing_frame_button_clicked);
    connect(gui_, &Gui::video_display_label_right_clicked, table_,
            &Table::on_video_display_label_right_clicked);
    connect(gui_, &Gui::sample_id_changed, table_, &Table::on_sample_id_changed);
    connect(gui_, &Gui::sample_added_changed, table_, &Table::on_sample_added_changed);
    connect(gui_, &Gui::sample_removed_changed, table_, &Table::on_sample_removed_changed);
    connect(gui_, &Gui::clear_csv_button_changed, table_, &Table::on_clear_csv_button_changed);
    connect(gui_, &Gui::load_csv_button_changed, table_, &Table::on_load_csv_button_changed);
    connect(gui_, &Gui::save_csv_button_changed, table_, &Table::on_save_csv_button_changed);
    connect(gui_, &Gui::clear_table_cells_changed, table_, &Table::on_clear_table_cells_changed);
    connect(gui_, &Gui::make_coordinates_manually, table_, &Table::on_make_coordinates_manually);
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    Main main;
    return app.exec();
}