#include "quappo/gui/gui.hpp"

#include <iostream>

Gui::Gui(QObject *parent) : QObject(parent) {
    // Init elements
    gui_main_ = new GuiMain();
    gui_mask_ = new GuiMask();
    gui_tracker_ = new GuiTracker();

    connect_to_gui_mask();
    connect_to_gui_main();
    connect_to_gui_tracker();
}

void Gui::show() {
    gui_main_->show();
}

void Gui::on_window_appearance_style_changed(const std::string &style) {
    // Basis-Stylesheet laden
    QFile baseFile(":/styles/base.qss");

    if (!baseFile.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Could not file base stylesheet";
        return;
    }

    QString stylesheet = QString::fromUtf8(baseFile.readAll());
    QFile themeFile(QString::fromStdString(style));
    if (!themeFile.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Theme couldn't be loaded:" << QString::fromStdString(style);
        return;
    }

    const QString theme = QString::fromUtf8(themeFile.readAll());
    const QStringList lines = theme.split('\n');
    QMap<QString, QString> colors;
    for (QString line : lines) {
        line = line.trimmed();

        if (line.isEmpty() || line.startsWith("//")) {
            continue;
        }

        const qsizetype separator = line.indexOf('=');

        if (separator < 0) {
            continue;
        }
        const QString key = line.left(separator).trimmed();
        const QString value = line.mid(separator + 1).trimmed();
        if (!key.isEmpty() && !value.isEmpty()) {
            colors.insert(key, value);
        }
    }
    const QRegularExpression regex(R"(\{\{([A-Z0-9_]+)\}\})");

    auto matches = regex.globalMatch(stylesheet);

    while (matches.hasNext()) {
        const auto match = matches.next();
        const QString placeholder = match.captured(0);
        const QString key = match.captured(1);

        if (!colors.contains(key)) {
            qWarning() << "Farbdefinition fehlt:" << key;
            return;
        }

        stylesheet.replace(placeholder, colors.value(key));
    }

    if (stylesheet.contains("{{")) {
        qWarning() << "Unresolved Placeholder for color";
        return;
    }
    qApp->setStyleSheet(stylesheet);
    if (!qobject_cast<RangeSliderStyle *>(qApp->style())) {
        qApp->setStyle(new RangeSliderStyle(qApp->style()));
    }
    gui_main_->set_current_frame_color(QColor(colors.value("SELECTION_BG")));
}

void Gui::init(QAbstractItemModel *model) {
    gui_main_->init_table_view(model);
    gui_main_->init_video_path();
    gui_main_->init_tail_length();
    gui_main_->init_all_videos_checkbox();
}

void Gui::on_mask_settings_button_clicked() {
    gui_mask_->show_mask_settings();
}

void Gui::on_tracker_settings_button_clicked() {
    gui_tracker_->show_tracker_settings();
}

void Gui::connect_to_gui_main() {
    connect(gui_main_, &GuiMain::video_folder_changed, this, &Gui::video_folder_changed);
    connect(gui_main_, &GuiMain::video_path_changed, this, &Gui::video_path_changed);
    connect(gui_main_, &GuiMain::all_videos_selected_changed, this, &Gui::all_videos_selected_changed);
    connect(gui_main_, &GuiMain::reset_button_clicked, this, &Gui::reset_button_clicked);
    connect(gui_main_, &GuiMain::skip_frames, this, &Gui::skip_frames);
    connect(gui_main_, &GuiMain::seek_frame, this, &Gui::seek_frame);
    connect(gui_main_, &GuiMain::play_pause_button_clicked, this, &Gui::play_pause_button_clicked);
    connect(gui_main_, &GuiMain::playback_speed_changed, this, &Gui::playback_speed_changed);
    connect(gui_main_, &GuiMain::mask_settings_button_clicked, this, &Gui::on_mask_settings_button_clicked);
    connect(gui_main_, &GuiMain::tracker_settings_button_clicked, this, &Gui::on_tracker_settings_button_clicked);
    connect(gui_main_, &GuiMain::skip_to_missing_frame_button_clicked, this, &Gui::skip_to_missing_frame_button_clicked);
    connect(gui_main_, &GuiMain::start_stop_tracker_button_clicked, this, &Gui::start_stop_tracker_button_clicked);
    connect(gui_main_, &GuiMain::tracker_changed, this, &Gui::tracker_changed);
    connect(gui_main_, &GuiMain::tail_changed, this, &Gui::tail_changed);
    connect(gui_main_, &GuiMain::show_all_button_clicked, this, &Gui::show_all_button_clicked);
    connect(gui_main_, &GuiMain::video_display_label_right_clicked, this, &Gui::video_display_label_right_clicked);
    connect(gui_main_, &GuiMain::sample_id_changed, this, &Gui::sample_id_changed);
    connect(gui_main_, &GuiMain::clear_csv_button_changed, this, &Gui::clear_csv_button_changed);
    connect(gui_main_, &GuiMain::load_csv_button_changed, this, &Gui::load_csv_button_changed);
    connect(gui_main_, &GuiMain::save_csv_button_changed, this, &Gui::save_csv_button_changed);
    connect(gui_main_, &GuiMain::clear_table_cells_changed, this, &Gui::clear_table_cells_changed);
    connect(gui_main_, &GuiMain::start_tracking_at_frame_changed, this, &Gui::start_tracking_at_frame_changed);
    connect(gui_main_, &GuiMain::make_coordinates_manually, this, &Gui::make_coordinates_manually);
    connect(gui_main_, &GuiMain::window_appearance_style_changed, this, &Gui::on_window_appearance_style_changed);
    connect(gui_main_, &GuiMain::start_tracking_from_clicked, this, &Gui::start_tracking_from_clicked);
    connect(gui_main_, &GuiMain::sample_added_changed, this, &Gui::sample_added_changed);
    connect(gui_main_, &GuiMain::sample_removed_changed, this, &Gui::sample_removed_changed);

    connect(this, &Gui::current_frame_changed, gui_main_, &GuiMain::on_current_frame_changed);
    connect(this, &Gui::current_time_changed, gui_main_, &GuiMain::on_current_time_changed);
    connect(this, &Gui::total_time_changed, gui_main_, &GuiMain::on_total_time_changed);
    connect(this, &Gui::total_frames_changed, gui_main_, &GuiMain::on_total_frames_changed);
    connect(this, &Gui::video_frame_ready, gui_main_, &GuiMain::on_video_frame_ready, Qt::QueuedConnection);
    connect(this, &Gui::mask_frame_ready, gui_main_, &GuiMain::on_mask_frame_ready);
    connect(this, &Gui::tracker_progress_changed, gui_main_, &GuiMain::on_tracker_progress_changed);
    connect(this, &Gui::tracker_state_changed, gui_main_, &GuiMain::on_tracker_state_changed);
    connect(this, &Gui::save_csv_status_changed, gui_main_, &GuiMain::on_save_csv_status_changed);
    connect(this, &Gui::video_player_state_changed, gui_main_, &GuiMain::on_video_player_state_changed);
    connect(this, &Gui::skip_to_missing_frame, gui_main_, &GuiMain::on_skip_to_missing_frame);
    connect(this, &Gui::mask_settings_requested, gui_mask_, &GuiMask::on_mask_settings_requested);
    connect(this, &Gui::tail_changed, gui_main_, &GuiMain::on_tail_changed);
    connect(this, &Gui::missing_data_count_changed, gui_main_, &GuiMain::on_missing_data_count_changed);
}

void Gui::connect_to_gui_mask() {
    connect(gui_mask_, &GuiMask::hue_min_changed, this, &Gui::hue_min_changed);
    connect(gui_mask_, &GuiMask::hue_max_changed, this, &Gui::hue_max_changed);
    connect(gui_mask_, &GuiMask::saturation_min_changed, this, &Gui::saturation_min_changed);
    connect(gui_mask_, &GuiMask::saturation_max_changed, this, &Gui::saturation_max_changed);
    connect(gui_mask_, &GuiMask::value_min_changed, this, &Gui::value_min_changed);
    connect(gui_mask_, &GuiMask::value_max_changed, this, &Gui::value_max_changed);
    connect(gui_mask_, &GuiMask::median_filter_selected_changed, this, &Gui::median_filter_selected_changed);
    connect(gui_mask_, &GuiMask::median_filter_value_changed, this, &Gui::median_filter_value_changed);
    connect(gui_mask_, &GuiMask::gaussian_filter_selected_changed, this, &Gui::gaussian_filter_selected_changed);
    connect(gui_mask_, &GuiMask::gaussian_filter_value_changed, this, &Gui::gaussian_filter_value_changed);
    connect(gui_mask_, &GuiMask::opening_selected_changed, this, &Gui::opening_selected_changed);
    connect(gui_mask_, &GuiMask::opening_value_changed, this, &Gui::opening_value_changed);
    connect(gui_mask_, &GuiMask::closing_selected_changed, this, &Gui::closing_selected_changed);
    connect(gui_mask_, &GuiMask::closing_value_changed, this, &Gui::closing_value_changed);
    connect(gui_mask_, &GuiMask::size_selected_changed, this, &Gui::size_selected_changed);
    connect(gui_mask_, &GuiMask::size_height_value_changed, this, &Gui::size_height_value_changed);
    connect(gui_mask_, &GuiMask::size_width_value_changed, this, &Gui::size_width_value_changed);
    connect(gui_mask_, &GuiMask::size_tolerance_value_changed, this, &Gui::size_tolerance_value_changed);
    connect(gui_mask_, &GuiMask::background_mode_changed, this, &Gui::background_mode_changed);
    connect(gui_mask_, &GuiMask::background_image_value_changed, this, &Gui::background_image_value_changed);
    connect(gui_mask_, &GuiMask::background_frame_value_changed, this, &Gui::background_frame_value_changed);
    connect(gui_mask_, &GuiMask::pipette_button_clicked, this, &Gui::pipette_button_clicked);
    connect(gui_mask_, &GuiMask::rectangle_button_clicked, this, &Gui::rectangle_button_clicked);
    connect(gui_mask_, &GuiMask::seek_frame, this, &Gui::seek_frame);

    connect(this, &Gui::current_frame_changed, gui_mask_, &GuiMask::on_current_frame_changed);
    connect(this, &Gui::total_frames_changed, gui_mask_, &GuiMask::on_total_frames_changed);
}

void Gui::connect_to_gui_tracker() {}