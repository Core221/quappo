#include "quappo/gui/gui_main.hpp"

#include <iostream>


GuiMain::GuiMain(QWidget* parent): 
    QMainWindow(parent),
    ui(new Ui::GuiMain)
{
    ui->setupUi(this);
    init_zoom_labels();
    init_editable_header();
    connect_zoom_labels();
    load_settings();
    find_videos();
}


GuiMain::~GuiMain()
{
    delete ui;
}

void GuiMain::closeEvent(QCloseEvent *event)
{
    save_settings();
    event->accept();
}


void GuiMain::init_table_view(QAbstractItemModel* model)
{
    ui->table_view->setModel(model);
    ui->table_view->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
}

void GuiMain::init_editable_header(){
    auto* header = new EditableHeader(Qt::Horizontal, ui->table_view);
    ui->table_view->setHorizontalHeader(header);
    connect(header, &EditableHeader::sample_id_changed, this, &GuiMain::on_sample_id_changed);
}

void GuiMain::init_zoom_labels(){

}

void GuiMain::connect_zoom_labels(){
    connect(ui->video_display_label, &ZoomLabel::zoom_label_right_clicked, this, &GuiMain::video_display_label_right_clicked);
}


// Video selection

void GuiMain::find_videos(){
    QString folder = ui->video_folder_edit->text();
    QDir dir(folder);
    ui->video_combo_box->clear();

    QStringList filters;
    filters << "*.mp4" << "*.avi" << "*.mkv" << "*.mov";
    QFileInfoList videos = dir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo& video : videos)
    {
        ui->video_combo_box->addItem(video.fileName(), video.absoluteFilePath());
    }
}

void GuiMain::on_video_folder_edit_editingFinished()
{
    find_videos();
}

void GuiMain::on_browse_button_clicked()
{
    QString folder = QFileDialog::getExistingDirectory(this, "Video-Ordner auswählen", "");
    if (!folder.isEmpty())
    {
        ui->video_folder_edit->setText(folder);
        find_videos();
    }
}

void GuiMain::on_video_combo_box_currentIndexChanged(int index)
{
    if (index < 0)
        return;
    QString video_path = ui->video_combo_box->itemData(index).toString();
    emit video_path_changed(video_path);
}

void GuiMain::on_all_videos_checkbox_stateChanged(int state)
{
    emit all_videos_selected_changed(state != 0);
}


// Video controls
void GuiMain::on_reset_button_clicked()
{
    emit reset_button_clicked();
}

void GuiMain::on_skip_backward_button_clicked()
{
    emit skip_frames(-10);
}

void GuiMain::on_previous_frame_button_clicked()
{
    emit skip_frames(-1);
}

void GuiMain::on_play_pause_button_clicked()
{
    emit play_pause_button_clicked();
}

void GuiMain::on_next_frame_button_clicked()
{
    emit skip_frames(1);
}

void GuiMain::on_skip_forward_button_clicked()
{
    emit skip_frames(10);
}

void GuiMain::on_playback_speed_combo_box_currentIndexChanged(int index)
{
    double speed = ui->playback_speed_combo_box->itemText(index).remove('x').toDouble();
    emit playback_speed_changed(speed);
}

void GuiMain::on_position_slider_sliderReleased()
{
    emit seek_frame(ui->position_slider->value());
}


// Mask settings

void GuiMain::on_mask_settings_button_clicked()
{
    std::cout << "Event: Mask settings button clicked" << std::endl;
    emit mask_settings_button_clicked();
}


// CSV / table controls

void GuiMain::on_clear_csv_button_clicked()
{
    emit clear_csv_button_clicked();
}

void GuiMain::on_load_csv_button_clicked()
{
    emit load_csv_button_clicked();
}

void GuiMain::on_save_csv_button_clicked()
{
    emit save_csv_button_clicked();
}

void GuiMain::on_skip_to_missing_frame_button_clicked()
{
    emit skip_to_missing_frame_button_clicked();
}


// Tracker

void GuiMain::on_start_stop_tracker_button_clicked()
{
    emit start_stop_tracker_button_clicked();
}

void GuiMain::on_tracker_combo_box_currentIndexChanged(int index)
{
    emit tracker_changed(index);
}

void GuiMain::on_tail_edit_textChanged(const QString& text)
{
    emit tail_changed(text.toInt());
}

void GuiMain::on_show_all_button_clicked()
{
    emit show_all_button_clicked();
}

void GuiMain::save_settings()
{
    QSettings settings("Quappo", "quappo");
    settings.setValue("video/folder", ui->video_folder_edit->text());
    settings.setValue("video/all_videos", ui->all_videos_checkbox->isChecked());
    settings.setValue("playback/speed", ui->playback_speed_combo_box->currentIndex());
    settings.setValue("tracker/index", ui->tracker_combo_box->currentIndex());
    settings.setValue("tracker/tail", ui->tail_edit->text());
    settings.sync();
}

void GuiMain::load_settings()
{
    QSettings settings("Quappo", "quappo");
    ui->video_folder_edit->setText(settings.value("video/folder", "").toString());
    ui->all_videos_checkbox->setChecked(settings.value("video/all_videos", false).toBool());
    ui->playback_speed_combo_box->setCurrentIndex(settings.value("playback/speed", 0).toInt());
    ui->tracker_combo_box->setCurrentIndex(settings.value("tracker/index", 0).toInt());
    ui->tail_edit->setText(settings.value("tracker/tail", "").toString());
}

//CALLBACKS FROM OTHER COMPONENTS

void GuiMain::on_current_frame_changed(int value) 
{

}
void GuiMain::on_current_time_changed(double value) 
{

}
void GuiMain::on_fps_changed(double value) 
{

}
void GuiMain::on_total_time_changed(double value) 
{

}
void GuiMain::on_total_frames_changed(int value) 
{

}
void GuiMain::on_video_frame_ready(const QImage& image)
{
    ui->video_display_label->setImage(image);
    ui->video_display_label->display();
}

void GuiMain::on_mask_frame_ready(const QImage& image) 
{

}
void GuiMain::on_tracker_progress_changed(int value) 
{
    
}

void GuiMain::on_sample_id_changed(int index, const QString& id)
{
    emit sample_id_changed(index, id);
}

