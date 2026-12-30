#include "quappo/gui/gui.hpp"

#include <QApplication>
#include <QDebug>
#include <QFile>
#include <QRegularExpression>

#include "range_slider_style.hpp"

Gui::Gui(QObject *parent) : QObject(parent) {

    gui_main_ = new GuiMain();
    gui_mask_ = new GuiMask(gui_main_);
    gui_tracker_ = new GuiTracker(gui_main_);

    connect_to_gui_mask();
    connect_to_gui_main();
    connect_to_gui_tracker();
}

Gui::~Gui() {
    delete gui_main_;
}

void Gui::show() {
    gui_main_->show();
}

void Gui::on_window_appearance_style_changed(const std::string &style) {
    QFile base_file(":/styles/base.qss");
    if (!base_file.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Could not open base stylesheet";
        return;
    }

    QString stylesheet = QString::fromUtf8(base_file.readAll());
    QFile theme_file(QString::fromStdString(style));
    if (!theme_file.open(QFile::ReadOnly | QFile::Text)) {
        qWarning() << "Theme couldn't be loaded:" << QString::fromStdString(style);
        return;
    }

    const QString theme = QString::fromUtf8(theme_file.readAll());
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

    static const QRegularExpression regex(R"(\{\{([A-Z0-9_]+)\}\})");
    auto matches = regex.globalMatch(stylesheet);

    while (matches.hasNext()) {
        const auto match = matches.next();
        const QString placeholder = match.captured(0);
        const QString key = match.captured(1);

        if (!colors.contains(key)) {
            qWarning() << "Color definitions missing:" << key;
            return;
        }

        stylesheet.replace(placeholder, colors.value(key));
    }

    if (stylesheet.contains("{{")) {
        qWarning() << "Unresolved Placeholder for color";
        return;
    }

    // In Gui::on_window_appearance_style_changed(const std::string &style):
    qApp->setStyleSheet(stylesheet);

    if (colors.contains("SELECTION_BG")) {
        gui_main_->set_current_frame_color(QColor(colors.value("SELECTION_BG")));
    }
}

void Gui::init(QAbstractItemModel *model) {
    gui_main_->init_table_view(model);
    gui_main_->init_video_path();
    gui_main_->init_tail_length();
    gui_main_->init_all_videos_checkbox();

    emit mask_settings_changed(gui_mask_->current_settings());
    emit tracker_settings_changed(gui_tracker_->current_settings());
}

void Gui::on_mask_settings_button_clicked() {
    gui_mask_->show_mask_settings();
}

void Gui::on_tracker_settings_button_clicked() {
    gui_tracker_->show_tracker_settings();
}

void Gui::on_calibration_distance_measured(double pixel_distance) {
    gui_tracker_->set_calibration_distance(pixel_distance);
}

void Gui::on_assignment_distance_measured(double pixel_distance) {
    gui_tracker_->set_measured_assignment_distance(pixel_distance);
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
    connect(gui_main_, &GuiMain::clear_csv_button_clicked, this, &Gui::clear_csv_button_clicked);
    connect(gui_main_, &GuiMain::load_csv_button_clicked, this, &Gui::load_csv_button_clicked);
    connect(gui_main_, &GuiMain::save_csv_button_clicked, this, &Gui::save_csv_button_clicked);
    connect(gui_main_, &GuiMain::clear_table_cells_requested, this, &Gui::clear_table_cells_requested);
    connect(gui_main_, &GuiMain::start_tracking_at_frame_requested, this, &Gui::start_tracking_at_frame_requested);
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
    connect(this, &Gui::tail_changed, gui_main_, &GuiMain::on_tail_changed);
    connect(this, &Gui::missing_data_count_changed, gui_main_, &GuiMain::on_missing_data_count_changed);
}

void Gui::connect_to_gui_mask() {
    connect(gui_mask_, &GuiMask::settings_changed, this, &Gui::mask_settings_changed);
    connect(gui_mask_, &GuiMask::pipette_button_clicked, this, &Gui::pipette_button_clicked);
    connect(gui_mask_, &GuiMask::seek_frame, this, &Gui::seek_frame);

    connect(this, &Gui::current_frame_changed, gui_mask_, &GuiMask::on_current_frame_changed);
    connect(this, &Gui::total_frames_changed, gui_mask_, &GuiMask::on_total_frames_changed);
    connect(this, &Gui::mask_settings_requested, gui_mask_, &GuiMask::on_mask_settings_requested);
}

void Gui::connect_to_gui_tracker() {
    connect(gui_tracker_, &GuiTracker::settings_changed, this, &Gui::tracker_settings_changed);
    connect(gui_tracker_, &GuiTracker::calibration_line_requested, this, &Gui::calibration_line_requested);
    connect(gui_tracker_, &GuiTracker::line_tool_requested, this, &Gui::line_tool_requested);

    connect(this, &Gui::tracker_settings_requested, gui_tracker_, &GuiTracker::on_tracker_settings_requested);
}
