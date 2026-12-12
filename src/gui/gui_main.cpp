#include "quappo/gui/gui_main.hpp"

#include <iostream>

GuiMain::GuiMain(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::GuiMain), fps_frame_count_(0),
      current_frame_delegate_(nullptr) {
    ui->setupUi(this);
    init_zoom_labels();
    init_editable_header();

    load_settings();
    find_videos();

    ui->table_view->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->table_view, &QTableView::customContextMenuRequested, this,
            &GuiMain::show_table_context_menu);
    fps_clock_.start();
    slider_clock_.start();
}

GuiMain::~GuiMain() {
    delete ui;
}

void GuiMain::closeEvent(QCloseEvent *event) {
    save_settings();
    event->accept();
}

void GuiMain::init_table_view(QAbstractItemModel *model) {
    ui->table_view->setModel(model);
    ui->table_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    current_frame_delegate_ = new CurrentFrameDelegate(this);
    ui->table_view->setItemDelegate(current_frame_delegate_);
    emit window_appearance_style_changed(theme_);
    connect(ui->table_view, &QTableView::clicked, this, &GuiMain::on_table_view_clicked);
}

void GuiMain::set_current_frame_color(const QColor &color) {
    if (!current_frame_delegate_) {
        return;
    }
    current_frame_delegate_->set_current_frame_color(color);
    ui->table_view->viewport()->update();
}

void GuiMain::init_editable_header() {
    auto *header = new EditableHeader(Qt::Horizontal, ui->table_view);
    ui->table_view->setHorizontalHeader(header);
    connect(header, &EditableHeader::sample_id_changed, this, &GuiMain::on_sample_id_changed);
    connect(header, &EditableHeader::sample_added_changed, this, &GuiMain::sample_added_changed);
    connect(header, &EditableHeader::sample_removed_changed, this,
            &GuiMain::sample_removed_changed);
}

void GuiMain::init_zoom_labels() {
    connect(ui->video_display_label, &ZoomLabel::zoom_label_right_clicked, this,
            &GuiMain::on_video_display_label_right_clicked);
}

void GuiMain::init_tail_length() {
    emit tail_changed(ui->tail_edit->text().toInt());
}

void GuiMain::init_all_videos_checkbox() {
    emit all_videos_selected_changed(ui->all_videos_checkbox->isChecked());
}

void GuiMain::init_video_path() {
    int index = ui->video_combo_box->currentIndex();
    if (index < 0) {
        return;
    }
    emit video_folder_changed(ui->video_folder_edit->text().toStdString());
    emit video_path_changed(ui->video_combo_box->itemData(index).toString().toStdString());
}

// Video selection

void GuiMain::find_videos() {
    QString folder = ui->video_folder_edit->text();
    QDir dir(folder);

    emit video_folder_changed(folder.toStdString());
    ui->video_combo_box->clear();
    QStringList filters;
    filters << "*.mp4" << "*.avi" << "*.mkv" << "*.mov";
    QFileInfoList videos = dir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo &video : videos) {
        ui->video_combo_box->addItem(video.fileName(), video.absoluteFilePath());
    }
}

void GuiMain::on_video_folder_edit_editingFinished() {
    find_videos();
    ui->video_folder_edit->clearFocus();
}

void GuiMain::on_browse_button_clicked() {
    QString folder = QFileDialog::getExistingDirectory(this, tr("Video-Ordner auswählen"), "",
                                                       QFileDialog::ShowDirsOnly |
                                                           QFileDialog::DontResolveSymlinks);
    if (!folder.isEmpty()) {
        ui->video_folder_edit->setText(folder);
        find_videos();
    }
    ui->browse_button->clearFocus();
}

void GuiMain::on_video_combo_box_currentIndexChanged(int index) {
    if (index < 0)
        return;
    emit video_path_changed(ui->video_combo_box->itemData(index).toString().toStdString());
    ui->video_combo_box->clearFocus();
}

void GuiMain::on_all_videos_checkbox_stateChanged(int state) {
    emit all_videos_selected_changed(state != 0);
    ui->all_videos_checkbox->clearFocus();
}

// Video controls
void GuiMain::on_reset_button_clicked() {
    emit reset_button_clicked();
    ui->reset_button->clearFocus();
}

void GuiMain::on_skip_backward_button_clicked() {
    emit skip_frames(-10);
    ui->skip_backward_button->clearFocus();
}

void GuiMain::on_previous_frame_button_clicked() {
    emit skip_frames(-1);
    ui->previous_frame_button->clearFocus();
}

void GuiMain::on_play_pause_button_clicked() {
    emit play_pause_button_clicked();
    ui->play_pause_button->clearFocus();
}

void GuiMain::on_next_frame_button_clicked() {
    emit skip_frames(1);
    ui->next_frame_button->clearFocus();
}

void GuiMain::on_skip_forward_button_clicked() {
    emit skip_frames(10);
    ui->skip_forward_button->clearFocus();
}

void GuiMain::on_playback_speed_combo_box_currentIndexChanged(int index) {
    double speed = ui->playback_speed_combo_box->itemText(index).remove('x').toDouble();
    emit playback_speed_changed(speed);
    ui->playback_speed_combo_box->clearFocus();
}

void GuiMain::on_position_slider_valueChanged(int value) {
    if (ui->position_slider->isSliderDown()) {
        if (slider_clock_.elapsed() >= 200) {
            slider_clock_.restart();
            emit seek_frame(value);
        }
    }
}

void GuiMain::on_position_slider_sliderReleased() {
    emit seek_frame(ui->position_slider->value());
}

// Mask settings

void GuiMain::on_mask_settings_button_clicked() {
    emit mask_settings_button_clicked();
    ui->mask_settings_button->clearFocus();
}

// CSV / table controls

void GuiMain::on_clear_csv_button_clicked() {
    QMessageBox::StandardButton reply =
        QMessageBox::question(this, "Delete CSV", "Really want to delete current Table?",
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        emit clear_csv_button_changed();
    }
    ui->clear_csv_button->clearFocus();
}

void GuiMain::on_load_csv_button_clicked() {
    QSettings settings("Quappo", "quappo");

    QString last_save_path = settings.value("csv/last_save_path", "").toString();
    QString default_path = last_save_path;

    if (default_path.isEmpty()) {
        default_path = ui->video_folder_edit->text();
    }

    QString file_name =
        QFileDialog::getOpenFileName(this, "Load CSV", default_path, "CSV-Dateien (*.csv)");
    if (!file_name.isEmpty()) {
        QFileInfo file_info(file_name);
        settings.setValue("csv/last_save_path", file_info.absolutePath());
        emit load_csv_button_changed(file_name.toStdString());
    }

    ui->load_csv_button->clearFocus();
}

void GuiMain::on_save_csv_button_clicked() {
    QSettings settings("Quappo", "quappo");
    QString last_save_path = settings.value("csv/last_save_path", "").toString();

    QString default_filename;
    int index = ui->video_combo_box->currentIndex();
    if (index >= 0) {
        QString video_path = ui->video_combo_box->itemData(index).toString();
        QFileInfo video_info(video_path);
        default_filename = video_info.completeBaseName() + ".csv";
    } else {
        default_filename = "export.csv";
    }

    QString default_path;
    if (!last_save_path.isEmpty()) {
        default_path = last_save_path + "/" + default_filename;
    } else if (index >= 0) {
        QString video_path = ui->video_combo_box->itemData(index).toString();
        QFileInfo video_info(video_path);
        default_path = video_info.absolutePath() + "/" + default_filename;
    } else {
        default_path = default_filename;
    }

    QString file_name =
        QFileDialog::getSaveFileName(this, "Save CSV", default_path, "CSV-Dateien (*.csv)");

    if (!file_name.isEmpty()) {
        QFile file(file_name);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.close();
            QFileInfo saved_file_info(file_name);
            settings.setValue("csv/last_save_path", saved_file_info.absolutePath());
            emit save_csv_button_changed(file_name.toStdString());
        }
    }
    ui->save_csv_button->clearFocus();
}

void GuiMain::on_skip_to_missing_frame_button_clicked() {
    const QString frame_text = ui->frame_label->text().section('/', 0, 0);
    const int current_frame = frame_text.section(':', 1, 1).trimmed().toInt();
    emit skip_to_missing_frame_button_clicked(current_frame);
    ui->skip_to_missing_frame_button->clearFocus();
}

// Tracker

void GuiMain::on_start_stop_tracker_button_clicked() {
    int index = ui->video_combo_box->currentIndex();
    emit start_stop_tracker_button_clicked(
        ui->video_combo_box->itemData(index).toString().toStdString());
    ui->start_stop_tracker_button->clearFocus();
}

void GuiMain::on_tracker_combo_box_currentIndexChanged(int index) {
    emit tracker_changed(index);
    ui->tracker_combo_box->clearFocus();
}

void GuiMain::on_tail_edit_editingFinished() {
    emit tail_changed(ui->tail_edit->text().toInt());
}

void GuiMain::on_show_all_button_clicked() {
    emit show_all_button_clicked();
    ui->show_all_button->clearFocus();
}

void GuiMain::on_start_tracking_at_frame_edit_textChanged(const QString &text) {
    emit start_tracking_at_frame_changed(
        ui->video_combo_box->currentData().toString().toStdString(), text.toInt());
}

void GuiMain::save_settings() {
    QSettings settings("Quappo", "quappo");
    settings.setValue("video/folder", ui->video_folder_edit->text());
    settings.setValue("video/all_videos", ui->all_videos_checkbox->isChecked());
    settings.setValue("tracker/index", ui->tracker_combo_box->currentIndex());
    settings.setValue("tracker/tail", ui->tail_edit->text());
    settings.setValue("appearance/theme", QString::fromStdString(theme_));

    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    settings.setValue("maximized", isMaximized());
    settings.setValue("fullscreen", isFullScreen());

    settings.sync();
}

void GuiMain::load_settings() {
    QSettings settings("Quappo", "quappo");
    ui->video_folder_edit->setText(settings.value("video/folder", "").toString());
    ui->all_videos_checkbox->setChecked(settings.value("video/all_videos", false).toBool());
    ui->playback_speed_combo_box->setCurrentIndex(3);
    ui->tracker_combo_box->setCurrentIndex(settings.value("tracker/index", 0).toInt());
    ui->tail_edit->setText(settings.value("tracker/tail", "10").toString());
    ui->start_tracking_at_frame_edit->setText("0");
    theme_ =
        (settings.value("appearance/theme", ":/styles/arctic_silver.qss").toString()).toStdString();

    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());

    if (settings.value("fullscreen", false).toBool()) {
        showFullScreen();
    } else if (settings.value("maximized", false).toBool()) {
        showMaximized();
    } else {
        showNormal();
    }
}

// CALLBACKS FROM OTHER COMPONENTS

void GuiMain::on_current_frame_changed(int value) {
    // Update slider position for video
    if (!ui->position_slider->isSliderDown()) {
        ui->position_slider->setValue(value);
    }

    // Update table view selection, if a model exists
    if (QAbstractItemModel *model = ui->table_view->model()) {
        if (value >= 0 && value < model->rowCount()) {
            const QModelIndex index = model->index(value, 0);
            ui->table_view->scrollTo(index, QAbstractItemView::EnsureVisible);
        }
    }

    if (current_frame_delegate_) {
        current_frame_delegate_->set_current_frame(value);
        ui->table_view->viewport()->update();
    }

    // Update GUI View
    QString text = ui->frame_label->text();
    const int slash = text.indexOf('/');
    if (slash != -1) {
        text = "Frame: " + QString::number(value) + text.mid(slash);
        ui->frame_label->setText(text);
    }
}

void GuiMain::on_current_time_changed(double value) {
    const int total_seconds = static_cast<int>(value);
    const int minutes = total_seconds / 60;
    const int seconds = total_seconds % 60;

    const QString current_time =
        QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
    QString text = ui->time_label->text();
    const int slash = text.indexOf('/');
    if (slash != -1) {
        text = "Time: " + current_time + text.mid(slash);
        ui->time_label->setText(text);
    }
}

// Styles

void GuiMain::on_midnight_purple_action_triggered() {
    theme_ = ":/styles/midnight_purple.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_graphite_orange_action_triggered() {
    theme_ = ":/styles/graphite_orange.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_crimson_obsidian_action_triggered() {
    theme_ = ":/styles/crimson_obsidian.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_obsidian_violet_action_triggered() {
    theme_ = ":/styles/obsidian_violet.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_midnight_ocean_action_triggered() {
    theme_ = ":/styles/midnight_ocean.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_emerald_noir_action_triggered() {
    theme_ = ":/styles/emerald_noir.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_graphite_pro_action_triggered() {
    theme_ = ":/styles/graphite_pro.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_rosewood_action_triggered() {
    theme_ = ":/styles/rosewood.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_arctic_silver_action_triggered() {
    theme_ = ":/styles/arctic_silver.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_amber_noir_action_triggered() {
    theme_ = ":/styles/amber_noir.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_cyberpunk_neon_action_triggered() {
    theme_ = ":/styles/cyberpunk_neon.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_sage_stone_action_triggered() {
    theme_ = ":/styles/sage_stone.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_nordic_frost_action_triggered() {
    theme_ = ":/styles/nordic_frost.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_ruby_dark_action_triggered() {
    theme_ = ":/styles/ruby_dark.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_sapphire_action_triggered() {
    theme_ = ":/styles/sapphire.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_copper_luxe_action_triggered() {
    theme_ = ":/styles/copper_luxe.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_monochrome_action_triggered() {
    theme_ = ":/styles/monochrome.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_lavender_mist_action_triggered() {
    theme_ = ":/styles/lavender_mist.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_midnight_teal_action_triggered() {
    theme_ = ":/styles/midnight_teal.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_sunset_ember_action_triggered() {
    theme_ = ":/styles/sunset_ember.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_amethyst_night_action_triggered() {
    theme_ = ":/styles/amethyst_night.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_alpine_mint_action_triggered() {
    theme_ = ":/styles/alpine_mint.qss";
    emit window_appearance_style_changed(theme_);
}

void GuiMain::on_champagne_noir_action_triggered() {
    theme_ = ":/styles/champagne_noir.qss";
    emit window_appearance_style_changed(theme_);
}

/*void GuiMain::on_fps_changed(double value)
{

}*/

void GuiMain::on_total_time_changed(double value) {
    const int total_seconds = static_cast<int>(value);
    const int minutes = total_seconds / 60;
    const int seconds = total_seconds % 60;

    const QString total_time =
        QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
    QString text = ui->time_label->text();
    const int slash = text.indexOf('/');
    if (slash == -1) {
        return;
    }

    text = text.left(slash + 1) + total_time;
    ui->time_label->setText(text);
}

void GuiMain::on_total_frames_changed(int value) {
    ui->position_slider->setRange(0, value - 1);
    QString text = ui->frame_label->text();
    const int slash = text.indexOf('/');
    if (slash == -1) {
        return;
    }
    text = text.left(slash + 1) + QString::number(value - 1);
    ui->frame_label->setText(text);
}

void GuiMain::on_video_frame_ready(const QImage &image) {
    ui->video_display_label->setImage(image);
    ui->video_display_label->display();

    fps_frame_count_++;

    const qint64 elapsed_ms = fps_clock_.elapsed();
    if (elapsed_ms >= 1000) {
        const double fps = fps_frame_count_ * 1000.0 / elapsed_ms;
        ui->fps_label->setText("FPS: " + QString::number(fps, 'f', 1));
        fps_frame_count_ = 0;
        fps_clock_.restart();
    }
}

void GuiMain::on_mask_frame_ready(const QImage &image) {
    ui->mask_display_label->setImage(image);
    ui->mask_display_label->display();
}

void GuiMain::on_tracker_progress_changed(int value) {
    ui->tracker_progress_bar->setValue(value);
}

void GuiMain::on_sample_id_changed(int index, const QString &id) {
    emit sample_id_changed(index, id.toStdString());
}

void GuiMain::on_save_csv_status_changed(bool value) {
    if (value) {
        statusBar()->showMessage("CSV erfolgreich gespeichert", 3000);
    } else {
        statusBar()->showMessage("Fehler beim Speichern der CSV", 5000);
    }
}

void GuiMain::on_table_view_clicked(const QModelIndex &index) {
    emit seek_frame(index.row());
}

void GuiMain::on_video_display_label_right_clicked(const int index_id, const QPointF &point) {

    const QAbstractItemModel *model = ui->table_view->model();
    int sample_index = 2; // default value
    if (model == nullptr) {
        return;
    }
    const int sample_count = model->columnCount() - 2;
    if (sample_count < 0) {
        return;
    }

    const QString frame_text = ui->frame_label->text().section('/', 0, 0);
    const int current_frame = frame_text.section(':', 1, 1).trimmed().toInt();

    QString sample_id;

    if (index_id == -1) {
        const QModelIndex index = ui->table_view->selectionModel()->currentIndex();
        if (ui->table_view->selectionModel()
                ->hasSelection()) // Cell is selected -> take the sample id of the choosen cell
        {
            if (index.column() >= 2) {
                sample_index = index.column();
            }
        } else { // Cell is not selected -> check for Nan or default 1
            for (int column = 2; column < model->columnCount(); ++column) {
                const QString value =
                    model->index(index.row(), column).data(Qt::DisplayRole).toString();
                if (value == "(0, 0)" || value.contains("NaN", Qt::CaseInsensitive)) {
                    sample_index = column; // Cell is Nan or (0,0)
                    break;
                }
            }
        }
    } else if (index_id <= sample_count) // Valid sample_id selected
    {
        sample_index = 1 + index_id;
    } else {
        statusBar()->showMessage("Selection: " + QString::number(index_id) + " is invalid.", 3000);
        return;
    }

    sample_id = model->headerData(sample_index, Qt::Horizontal, Qt::DisplayRole).toString();
    if (current_frame + 1 < model->rowCount()) {
        ui->table_view->setCurrentIndex(model->index(current_frame + 1, sample_index));
    }
    emit video_display_label_right_clicked(
        sample_id.toStdString(), current_frame,
        cv::Point2f(static_cast<float>(point.x()), static_cast<float>(point.y())));
    emit seek_frame(current_frame + 1);
}

void GuiMain::on_skip_to_missing_frame(const std::string &sample_id, int frame) {
    const QAbstractItemModel *model = ui->table_view->model();
    if (model == nullptr)
        return;

    for (int column = 2; column < model->columnCount(); ++column) {
        if (model->headerData(column, Qt::Horizontal, Qt::DisplayRole).toString().toStdString() ==
            sample_id) {
            const QModelIndex index = model->index(frame, column);
            // ui->table_view->setCurrentIndex(index);
            // ui->table_view->scrollTo(index, QAbstractItemView::EnsureVisible);
            emit seek_frame(frame);
            return;
        }
    }
}

void GuiMain::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Space) {
        emit play_pause_button_clicked();
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_Delete) {
        clear_cells();
        event->accept();
        return;
    }

    QMainWindow::keyPressEvent(event);
}

void GuiMain::clear_cells() {
    if (ui->table_view == nullptr || ui->table_view->model() == nullptr ||
        ui->table_view->selectionModel() == nullptr) {
        return;
    }

    const QModelIndexList indexes = ui->table_view->selectionModel()->selectedIndexes();
    std::map<std::string, std::vector<int>> selected_frames;
    for (const QModelIndex &index : indexes) {
        if (index.column() < 2) {
            continue;
        }
        const std::string sample_id =
            ui->table_view->model()
                ->headerData(index.column(), Qt::Horizontal, Qt::DisplayRole)
                .toString()
                .toStdString();
        selected_frames[sample_id].emplace_back(index.row());
    }
    if (!selected_frames.empty()) {
        emit clear_table_cells_changed(selected_frames);
    }
}

void GuiMain::on_tracker_state_changed(const std::string &id, bool value) {
    const int index = ui->video_combo_box->currentIndex();

    if (index < 0 || id != ui->video_combo_box->itemData(index).toString().toStdString()) {
        return;
    }

    if (value) {
        ui->start_stop_tracker_button->setText("Pause Tracking");
    } else {
        ui->start_stop_tracker_button->setText("Start Tracking");
    }
}

void GuiMain::on_tail_changed(int value) {
    ui->tail_edit->setText(QString::number(value));
}

void GuiMain::on_video_player_state_changed(bool state) {
    if (!state) {
        ui->play_pause_button->setText("Play");
    } else {
        ui->play_pause_button->setText("Pause");
    }
}

void GuiMain::show_table_context_menu(const QPoint &pos) {
    QMenu menu(this);
    QModelIndex index = ui->table_view->indexAt(pos);
    if (!index.isValid()) {
        return;
    }

    QAction *start_tracking_action = menu.addAction("Start tracking from here");
    QAction *write_protected_action = menu.addAction("Set to write protected");
    QAction *delete_action = menu.addAction("Delete selected cells");

    QAction *selected_action = menu.exec(ui->table_view->viewport()->mapToGlobal(pos));

    if (selected_action == start_tracking_action) {
        int index_video_combo_box = ui->video_combo_box->currentIndex();
        emit start_tracking_from_clicked(
            ui->video_combo_box->itemData(index_video_combo_box).toString().toStdString(),
            index.row());
        ui->video_combo_box->clearFocus();
    } else if (selected_action == write_protected_action) {
        const QModelIndexList indexes = ui->table_view->selectionModel()->selectedIndexes();
        std::map<std::string, std::vector<int>> selected_frames;
        for (const QModelIndex &index : indexes) {
            if (index.column() < 2) {
                continue;
            }
            const std::string sample_id =
                ui->table_view->model()
                    ->headerData(index.column(), Qt::Horizontal, Qt::DisplayRole)
                    .toString()
                    .toStdString();
            selected_frames[sample_id].push_back(index.row());
        }
        if (!selected_frames.empty()) {
            emit make_coordinates_manually(selected_frames);
        }

    } else if (selected_action == delete_action) {
        clear_cells();
    }
}

void GuiMain::on_missing_data_count_changed(std::size_t count) {
    ui->skip_to_missing_frame_button->setText(QString("Skip to missing frames (%1)").arg(count));
}