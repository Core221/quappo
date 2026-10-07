#include "quappo/tracker.hpp"
#include <iostream>

Tracker::Tracker(QObject* parent): 
    QObject(parent)
{

}

Tracker::~Tracker()
{
}


void Tracker::on_video_folder_changed(const QString& text)
{
    std::cout << "Video folder changed: " << text.toStdString() << std::endl;
}

void Tracker::on_video_path_changed(const QString& text)
{
    std::cout << "Video path changed: " << text.toStdString() << std::endl;
}

void Tracker::on_all_videos_selected_changed(bool value)
{
    std::cout << "Track all videos changed: " << (value ? "true" : "false") << std::endl;
}

void Tracker::on_start_stop_tracker_button_clicked()
{
    std::cout << "Start/Stop tracker button clicked" << std::endl;
}

void Tracker::on_tracker_changed(int index)
{
    std::cout << "Tracker changed: index = " << index << std::endl;
}

void Tracker::on_mask_to_tracker(const QImage& image)
{
    std::cout << "Mask received by tracker: " << image.width() << "x" << image.height() << std::endl;
}
