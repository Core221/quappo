#include "quappo/tracker.hpp"
#include <iostream>

Tracker::Tracker(QObject* parent)
    : QObject(parent)
{

}

Tracker::~Tracker()
{
}


void Tracker::on_video_folder_changed(const QString& text)
{
}

void Tracker::on_video_path_changed(const QString& text)
{
}

void Tracker::on_all_videos_selected_changed(bool value)
{
}

void Tracker::on_start_stop_tracker_button_clicked()
{
}

void Tracker::on_tracker_changed(int index)
{
}

void Tracker::on_mask_to_tracker(const QImage& image)
{
}
