#include "quappo/gui/gui_main.hpp"
#include "ui_gui_main.h"

#include <QAction>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QMenu>
#include <QMessageBox>
#include <QPair>
#include <QPointF>
#include <QSettings>
#include <algorithm>

#include "quappo/gui/editable_header.hpp"

GuiMain::GuiMain(QWidget *parent) : QMainWindow(parent), ui(new Ui::GuiMain) {
    ui->setupUi(this);
    init_splitters();
    init_zoom_labels();
    init_editable_header();
    init_theme_actions();
    init_menu_actions();

    load_settings();
    find_videos();

    ui->table_view->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->table_view, &QTableView::customContextMenuRequested, this, &GuiMain::show_table_context_menu);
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

void GuiMain::init_splitters() {
    // 1. Linken Video-Bereich in ein Container-Widget verpacken
    ui->main_layout->removeItem(ui->video_panel_layout);
    auto *video_panel = new QWidget(this);
    video_panel->setLayout(ui->video_panel_layout);

    // 2. Rechten Bereich aus der Grid-Spalte lösen
    ui->main_layout->removeItem(ui->analysis_panel_layout);

    // 2a. Oberer rechter Teil: Binary Mask Header + Mask Display
    ui->analysis_panel_layout->removeItem(ui->mask_header_layout);
    ui->analysis_panel_layout->removeWidget(ui->mask_display_label);
    auto *mask_layout = new QVBoxLayout();
    mask_layout->setContentsMargins(0, 0, 0, 0);
    mask_layout->addLayout(ui->mask_header_layout);
    mask_layout->addWidget(ui->mask_display_label, 1);
    auto *mask_panel = new QWidget(this);
    mask_panel->setLayout(mask_layout);

    // 2b. Unterer rechter Teil: Tabelle + CSV-Buttons
    ui->analysis_panel_layout->removeWidget(ui->table_view);
    ui->analysis_panel_layout->removeItem(ui->table_controls_layout);
    auto *table_layout = new QVBoxLayout();
    table_layout->setContentsMargins(0, 0, 0, 0);
    table_layout->addWidget(ui->table_view, 1);
    table_layout->addLayout(ui->table_controls_layout);
    auto *table_panel = new QWidget(this);
    table_panel->setLayout(table_layout);

    delete ui->analysis_panel_layout;
    ui->analysis_panel_layout = nullptr;

    // 3. Vertikaler Splitter (Maske oben / Tabelle unten)
    right_splitter_ = new QSplitter(Qt::Vertical, this);
    right_splitter_->setChildrenCollapsible(false);
    right_splitter_->addWidget(mask_panel);
    right_splitter_->addWidget(table_panel);
    right_splitter_->setStretchFactor(0, 8);
    right_splitter_->setStretchFactor(1, 11);

    // 4. Horizontaler Splitter (Video links / Analyse rechts)
    main_splitter_ = new QSplitter(Qt::Horizontal, this);
    main_splitter_->setChildrenCollapsible(false);
    main_splitter_->addWidget(video_panel);
    main_splitter_->addWidget(right_splitter_);
    main_splitter_->setStretchFactor(0, 8);
    main_splitter_->setStretchFactor(1, 4);

    // 5. Haupt-Splitter in Zeile 0 über beide Spalten einfügen
    ui->main_layout->addWidget(main_splitter_, 0, 0, 1, 2);
}

void GuiMain::init_menu_actions() {
    // File
    connect(ui->open_video_folder_action, &QAction::triggered, this, &GuiMain::on_browse_button_clicked);
    connect(ui->load_csv_action, &QAction::triggered, this, &GuiMain::on_load_csv_button_clicked);
    connect(ui->save_csv_action, &QAction::triggered, this, &GuiMain::on_save_csv_button_clicked);
    connect(ui->exit_action, &QAction::triggered, this, &QWidget::close);

    // Edit
    connect(ui->delete_cells_action, &QAction::triggered, this, &GuiMain::clear_cells);
    connect(ui->write_protect_cells_action, &QAction::triggered, this, [this]() {
        const auto selected_frames = selected_sample_frames();
        if (!selected_frames.empty()) {
            emit make_coordinates_manually(selected_frames);
        }
    });
    connect(ui->clear_csv_action, &QAction::triggered, this, &GuiMain::on_clear_csv_button_clicked);

    // Navigation
    connect(ui->prev_frame_action, &QAction::triggered, this, &GuiMain::on_previous_frame_button_clicked);
    connect(ui->next_frame_action, &QAction::triggered, this, &GuiMain::on_next_frame_button_clicked);
    connect(ui->skip_backward_action, &QAction::triggered, this, &GuiMain::on_skip_backward_button_clicked);
    connect(ui->skip_forward_action, &QAction::triggered, this, &GuiMain::on_skip_forward_button_clicked);
    connect(ui->skip_missing_frame_action, &QAction::triggered, this, &GuiMain::on_skip_to_missing_frame_button_clicked);

    // Settings
    connect(ui->mask_settings_action, &QAction::triggered, this, &GuiMain::on_mask_settings_button_clicked);
    connect(ui->tracker_settings_action, &QAction::triggered, this, &GuiMain::on_tracker_settings_button_clicked);
}

void GuiMain::init_theme_actions() {
    const QList<QPair<QAction *, QString>> themes = {
        {ui->midnight_purple_action, ":/styles/midnight_purple.qss"},
        {ui->graphite_orange_action, ":/styles/graphite_orange.qss"},
        {ui->crimson_obsidian_action, ":/styles/crimson_obsidian.qss"},
        {ui->obsidian_violet_action, ":/styles/obsidian_violet.qss"},
        {ui->midnight_ocean_action, ":/styles/midnight_ocean.qss"},
        {ui->emerald_noir_action, ":/styles/emerald_noir.qss"},
        {ui->graphite_pro_action, ":/styles/graphite_pro.qss"},
        {ui->rosewood_action, ":/styles/rosewood.qss"},
        {ui->arctic_silver_action, ":/styles/arctic_silver.qss"},
        {ui->amber_noir_action, ":/styles/amber_noir.qss"},
        {ui->cyberpunk_neon_action, ":/styles/cyberpunk_neon.qss"},
        {ui->sage_stone_action, ":/styles/sage_stone.qss"},
        {ui->nordic_frost_action, ":/styles/nordic_frost.qss"},
        {ui->ruby_dark_action, ":/styles/ruby_dark.qss"},
        {ui->sapphire_action, ":/styles/sapphire.qss"},
        {ui->copper_luxe_action, ":/styles/copper_luxe.qss"},
        {ui->monochrome_action, ":/styles/monochrome.qss"},
        {ui->lavender_mist_action, ":/styles/lavender_mist.qss"},
        {ui->midnight_teal_action, ":/styles/midnight_teal.qss"},
        {ui->sunset_ember_action, ":/styles/sunset_ember.qss"},
        {ui->amethyst_night_action, ":/styles/amethyst_night.qss"},
        {ui->alpine_mint_action, ":/styles/alpine_mint.qss"},
        {ui->champagne_noir_action, ":/styles/champagne_noir.qss"},
    };

    for (const auto &entry : themes) {
        if (entry.first != nullptr) {
            connect(entry.first, &QAction::triggered, this, [this, path = entry.second]() {
                theme_ = path.toStdString();
                emit window_appearance_style_changed(theme_);
            });
        }
    }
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
    connect(header, &EditableHeader::sample_removed_changed, this, &GuiMain::sample_removed_changed);
}

void GuiMain::init_zoom_labels() {
    connect(ui->video_display_label, &ZoomLabel::zoom_label_right_clicked, this, &GuiMain::on_video_display_label_right_clicked);
}

void GuiMain::init_tail_length() {
    emit tail_changed(ui->tail_edit->text().toInt());
}

void GuiMain::init_all_videos_checkbox() {
    emit all_videos_selected_changed(ui->all_videos_checkbox->isChecked());
}

void GuiMain::init_video_path() {
    const int index = ui->video_combo_box->currentIndex();
    if (index < 0) {
        return;
    }
    emit video_folder_changed(ui->video_folder_edit->text().toStdString());
    emit video_path_changed(ui->video_combo_box->itemData(index).toString().toStdString());
}
// ============================================================
// Video selection & controls
// ============================================================

void GuiMain::find_videos() {
    const QString folder = ui->video_folder_edit->text();
    const QDir dir(folder);

    emit video_folder_changed(folder.toStdString());
    ui->video_combo_box->clear();
    const QStringList filters = {"*.mp4", "*.avi", "*.mkv", "*.mov"};
    const QFileInfoList videos = dir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo &video : videos) {
        ui->video_combo_box->addItem(video.fileName(), video.absoluteFilePath());
    }
}

void GuiMain::on_video_folder_edit_editingFinished() {
    find_videos();
    ui->video_folder_edit->clearFocus();
}

void GuiMain::on_browse_button_clicked() {
    const QString folder = QFileDialog::getExistingDirectory(this, tr("Video-Ordner auswählen"), "", QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    if (!folder.isEmpty()) {
        ui->video_folder_edit->setText(folder);
        find_videos();
    }
    ui->browse_button->clearFocus();
}

void GuiMain::on_video_combo_box_currentIndexChanged(int index) {
    if (index < 0) {
        return;
    }
    emit video_path_changed(ui->video_combo_box->itemData(index).toString().toStdString());
    ui->video_combo_box->clearFocus();
}

void GuiMain::on_all_videos_checkbox_stateChanged(int state) {
    emit all_videos_selected_changed(state != 0);
    ui->all_videos_checkbox->clearFocus();
}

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
    const double speed = ui->playback_speed_combo_box->itemText(index).remove('x').toDouble();
    emit playback_speed_changed(speed);
    ui->playback_speed_combo_box->clearFocus();
}

void GuiMain::on_position_slider_valueChanged(int value) {
    if (ui->position_slider->isSliderDown() && slider_clock_.elapsed() >= 200) {
        slider_clock_.restart();
        emit seek_frame(value);
    }
}

void GuiMain::on_position_slider_sliderReleased() {
    emit seek_frame(ui->position_slider->value());
}

void GuiMain::on_mask_settings_button_clicked() {
    emit mask_settings_button_clicked();
    ui->mask_settings_button->clearFocus();
}

void GuiMain::on_tracker_settings_button_clicked() {
    emit tracker_settings_button_clicked();
    ui->tracker_settings_button->clearFocus();
}

// ============================================================
// CSV / table controls
// ============================================================

void GuiMain::on_clear_csv_button_clicked() {
    const auto reply = QMessageBox::question(this, "Delete CSV", "Really want to delete current Table?", QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        emit clear_csv_button_clicked();
    }
    ui->clear_csv_button->clearFocus();
}

void GuiMain::on_load_csv_button_clicked() {
    QSettings settings("Quappo", "quappo");
    QString default_path = settings.value("csv/last_save_path", "").toString();
    if (default_path.isEmpty()) {
        default_path = ui->video_folder_edit->text();
    }

    const QString file_name = QFileDialog::getOpenFileName(this, "Load CSV", default_path, "CSV-Dateien (*.csv)");
    if (!file_name.isEmpty()) {
        settings.setValue("csv/last_save_path", QFileInfo(file_name).absolutePath());
        emit load_csv_button_clicked(file_name.toStdString());
    }
    ui->load_csv_button->clearFocus();
}

void GuiMain::on_save_csv_button_clicked() {
    QSettings settings("Quappo", "quappo");
    const QString last_save_path = settings.value("csv/last_save_path", "").toString();

    QString default_filename = "export.csv";
    const int index = ui->video_combo_box->currentIndex();
    if (index >= 0) {
        const QFileInfo video_info(ui->video_combo_box->itemData(index).toString());
        default_filename = video_info.completeBaseName() + ".csv";
    }

    QString default_path = default_filename;
    if (!last_save_path.isEmpty()) {
        default_path = last_save_path + "/" + default_filename;
    } else if (index >= 0) {
        const QFileInfo video_info(ui->video_combo_box->itemData(index).toString());
        default_path = video_info.absolutePath() + "/" + default_filename;
    }

    const QString file_name = QFileDialog::getSaveFileName(this, "Save CSV", default_path, "CSV-Dateien (*.csv)");
    if (!file_name.isEmpty()) {
        QFile file(file_name);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.close();
            settings.setValue("csv/last_save_path", QFileInfo(file_name).absolutePath());
            emit save_csv_button_clicked(file_name.toStdString());
        }
    }
    ui->save_csv_button->clearFocus();
}

void GuiMain::on_skip_to_missing_frame_button_clicked() {
    emit skip_to_missing_frame_button_clicked(current_frame_);
    ui->skip_to_missing_frame_button->clearFocus();
}
// ============================================================
// Tracker & Settings
// ============================================================

void GuiMain::on_start_stop_tracker_button_clicked() {
    const int index = ui->video_combo_box->currentIndex();
    if (index < 0) {
        return;
    }
    emit start_stop_tracker_button_clicked(ui->video_combo_box->itemData(index).toString().toStdString());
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
    emit start_tracking_from_clicked(ui->video_combo_box->currentData().toString().toStdString(), text.toInt());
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

    if (main_splitter_) {
        settings.setValue("splitter/main", main_splitter_->saveState());
    }
    if (right_splitter_) {
        settings.setValue("splitter/right", right_splitter_->saveState());
    }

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
    theme_ = settings.value("appearance/theme", ":/styles/arctic_silver.qss").toString().toStdString();

    restoreGeometry(settings.value("geometry").toByteArray());
    restoreState(settings.value("windowState").toByteArray());

    if (main_splitter_ && settings.contains("splitter/main")) {
        main_splitter_->restoreState(settings.value("splitter/main").toByteArray());
    }
    if (right_splitter_ && settings.contains("splitter/right")) {
        right_splitter_->restoreState(settings.value("splitter/right").toByteArray());
    }

    if (settings.value("fullscreen", false).toBool()) {
        showFullScreen();
    } else if (settings.value("maximized", false).toBool()) {
        showMaximized();
    } else {
        showNormal();
    }
}

// ============================================================
// Callbacks from other components
// ============================================================

void GuiMain::on_current_frame_changed(int value) {
    current_frame_ = value;

    if (!ui->position_slider->isSliderDown()) {
        ui->position_slider->setValue(value);
    }

    if (QAbstractItemModel *model = ui->table_view->model()) {
        if (value >= 0 && value < model->rowCount()) {
            ui->table_view->scrollTo(model->index(value, 0), QAbstractItemView::EnsureVisible);
        }
    }

    if (current_frame_delegate_) {
        current_frame_delegate_->set_current_frame(value);
        ui->table_view->viewport()->update();
    }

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

    const QString current_time = QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
    QString text = ui->time_label->text();
    const int slash = text.indexOf('/');
    if (slash != -1) {
        text = "Time: " + current_time + text.mid(slash);
        ui->time_label->setText(text);
    }
}

void GuiMain::on_total_time_changed(double value) {
    const int total_seconds = static_cast<int>(value);
    const int minutes = total_seconds / 60;
    const int seconds = total_seconds % 60;

    const QString total_time = QString("%1:%2").arg(minutes, 2, 10, QChar('0')).arg(seconds, 2, 10, QChar('0'));
    QString text = ui->time_label->text();
    const int slash = text.indexOf('/');
    if (slash != -1) {
        ui->time_label->setText(text.left(slash + 1) + total_time);
    }
}

void GuiMain::on_total_frames_changed(int value) {
    const int max_frame = std::max(0, value - 1);
    ui->position_slider->setRange(0, max_frame);

    QString text = ui->frame_label->text();
    const int slash = text.indexOf('/');
    if (slash != -1) {
        ui->frame_label->setText(text.left(slash + 1) + QString::number(max_frame));
    }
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

void GuiMain::on_video_display_label_right_clicked(int index_id, const QPointF &point) {
    const QAbstractItemModel *model = ui->table_view->model();
    if (model == nullptr) {
        return;
    }

    const int sample_count = model->columnCount() - 2;
    if (sample_count <= 0) {
        return;
    }

    int sample_index = 2;
    if (index_id == -1) {
        const auto *selection = ui->table_view->selectionModel();
        if (selection && selection->hasSelection() && selection->currentIndex().column() >= 2) {
            sample_index = selection->currentIndex().column();
        } else if (current_frame_ >= 0 && current_frame_ < model->rowCount()) {
            for (int column = 2; column < model->columnCount(); ++column) {
                const QString value = model->index(current_frame_, column).data(Qt::DisplayRole).toString();
                if (value == "(0, 0)" || value.contains("NaN", Qt::CaseInsensitive)) {
                    sample_index = column;
                    break;
                }
            }
        }
    } else if (index_id >= 1 && index_id <= sample_count) {
        sample_index = 1 + index_id;
    } else {
        statusBar()->showMessage("Selection: " + QString::number(index_id) + " is invalid.", 3000);
        return;
    }

    const QString sample_id = model->headerData(sample_index, Qt::Horizontal, Qt::DisplayRole).toString();
    if (current_frame_ + 1 < model->rowCount()) {
        ui->table_view->setCurrentIndex(model->index(current_frame_ + 1, sample_index));
    }

    emit video_display_label_right_clicked(sample_id.toStdString(), current_frame_, cv::Point2f(static_cast<float>(point.x()), static_cast<float>(point.y())));
    emit seek_frame(current_frame_ + 1);
}

void GuiMain::on_skip_to_missing_frame(const std::string &sample_id, int frame) {
    const QAbstractItemModel *model = ui->table_view->model();
    if (model == nullptr) {
        return;
    }

    for (int column = 2; column < model->columnCount(); ++column) {
        if (model->headerData(column, Qt::Horizontal, Qt::DisplayRole).toString().toStdString() == sample_id) {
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

std::map<std::string, std::vector<int>> GuiMain::selected_sample_frames() const {
    std::map<std::string, std::vector<int>> selected_frames;
    if (!ui->table_view || !ui->table_view->model() || !ui->table_view->selectionModel()) {
        return selected_frames;
    }

    const QAbstractItemModel *model = ui->table_view->model();
    for (const QModelIndex &index : ui->table_view->selectionModel()->selectedIndexes()) {
        if (index.column() < 2) {
            continue;
        }
        const std::string sample_id = model->headerData(index.column(), Qt::Horizontal, Qt::DisplayRole).toString().toStdString();
        selected_frames[sample_id].push_back(index.row());
    }
    return selected_frames;
}

void GuiMain::clear_cells() {
    const auto selected_frames = selected_sample_frames();
    if (!selected_frames.empty()) {
        emit clear_table_cells_requested(selected_frames);
    }
}

void GuiMain::on_tracker_state_changed(const std::string &id, bool value) {
    const int index = ui->video_combo_box->currentIndex();
    if (index < 0 || id != ui->video_combo_box->itemData(index).toString().toStdString()) {
        return;
    }

    ui->start_stop_tracker_button->setText(value ? "Pause Tracking" : "Start Tracking");
}

void GuiMain::on_tail_changed(int value) {
    ui->tail_edit->setText(QString::number(value));
}

void GuiMain::on_video_player_state_changed(bool state) {
    ui->play_pause_button->setText(state ? "Pause" : "Play");
}

void GuiMain::show_table_context_menu(const QPoint &pos) {
    const QModelIndex index = ui->table_view->indexAt(pos);
    if (!index.isValid()) {
        return;
    }

    QMenu menu(this);
    QAction *start_tracking_action = menu.addAction("Start tracking from here");
    QAction *write_protected_action = menu.addAction("Set to write protected");
    QAction *delete_action = menu.addAction("Delete selected cells");

    QAction *selected_action = menu.exec(ui->table_view->viewport()->mapToGlobal(pos));
    if (selected_action == start_tracking_action) {
        const int video_idx = ui->video_combo_box->currentIndex();
        if (video_idx >= 0) {
            emit start_tracking_from_clicked(ui->video_combo_box->itemData(video_idx).toString().toStdString(), index.row());
        }
        ui->video_combo_box->clearFocus();
    } else if (selected_action == write_protected_action) {
        const auto selected_frames = selected_sample_frames();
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
