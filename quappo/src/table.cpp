#include "quappo/table.hpp"
#include <iostream>
#include <QRandomGenerator>

Table::Table(QObject* parent): 
    QAbstractTableModel(parent),
    active_dataset_(nullptr),
    auto_id_(true)
{
}

bool Table::dataset_exists(const QString& video_path) const
{
    for (const Dataset& dataset : datasets_)
    {
        if (dataset.get_video_path() == video_path){
            return true;
        }
    }
    return false;
}

void Table::create_dataset(const QString& video_path)
{
    datasets_.emplace_back(video_path); //creates a new Dataset object with video_path as id

    Dataset& dataset = datasets_.back();
    if (auto_id_)
    {
        dataset.set_sample_ids(get_sample_ids_from_video_path(video_path));
    }
}

void Table::load_dataset(const QString& video_path)
{
    for (Dataset& dataset : datasets_)
    {
        if (dataset.get_video_path() == video_path)
        {
            active_dataset_ = &dataset;
            return;
        }
    }
    active_dataset_ = nullptr;
}

Dataset* Table::get_dataset(const QString& video_path)
{
    for (Dataset& dataset : datasets_)
    {
        if (dataset.get_video_path() == video_path)
            return &dataset;
    }

    return nullptr;
}

std::vector<QString> Table::get_sample_ids_from_video_path(const QString& video_path) const
{
    std::vector<QString> ids;

    const QString filename = QFileInfo(video_path).completeBaseName();
    const QStringList parts = filename.split('_', Qt::SkipEmptyParts);

    for (const QString& part : parts)
        ids.push_back(part);

    return ids;
}



//Abstract table view
int Table::rowCount(const QModelIndex& parent) const
{
    if (parent.isValid()){
        return 0;
    }
    return active_dataset_ ? active_dataset_->size() / 2 : 0;
}

int Table::columnCount(const QModelIndex& parent) const
{
    if (parent.isValid() || !active_dataset_){
        return 0;
    }
    return 2 + active_dataset_->get_sample_ids().size();
}


QVariant Table::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || !active_dataset_ || role != Qt::DisplayRole){
        return {};
    }
    const int frame = index.row();

    if (index.column() == 0){
        return frame;
    }
        
    if (index.column() == 1)
    {
        for (const Coordinate& coordinate : active_dataset_->coordinates())
        {
            if (coordinate.frame == frame)
                return coordinate.time;
        }

        return {};
    }

    const int sample_index = index.column() - 2;
    const auto& sample_ids = active_dataset_->get_sample_ids();

    if (sample_index < 0 || sample_index >= static_cast<int>(sample_ids.size())){
        return {};
    }

    const QString& sample_id = sample_ids[sample_index];

    for (const Coordinate& coordinate : active_dataset_->coordinates())
    {
        if (coordinate.frame == frame && coordinate.sample_id == sample_id)
        {
            return QString("(%1, %2)").arg(coordinate.point.x()).arg(coordinate.point.y());
        }
    }

    return {};
}

QVariant Table::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return {};

    if (orientation == Qt::Horizontal)
    {
        if (section == 0){
            return "frame";
        }
        if (section == 1){
            return "time";
        }
        if (active_dataset_)
        {
            const auto& ids = active_dataset_->get_sample_ids();
            if (section - 2 < static_cast<int>(ids.size())){
                return ids[section - 2];
            }
        }
        return {};
    }
    return section + 1;
}


//Callback slots
void Table::on_video_path_changed(const QString& text)
{
    beginResetModel();
    if (!dataset_exists(text))
    {
        create_dataset(text);
        std::cout << "New dataset created" << std::endl;
    }
    load_dataset(text);
    endResetModel();
    std::cout << "Dataset loaded: " << text.toStdString() << std::endl;
}

void Table::on_clear_csv_button_clicked()
{
    std::cout << "Clear current dataset" << std::endl;
}

void Table::on_load_csv_button_clicked()
{
    std::cout << "Load Dataset" << std::endl;
}

void Table::on_save_csv_button_clicked()
{
    std::cout << "Save Dataset" << std::endl;
}

void Table::on_skip_to_missing_frame_button_clicked()
{
    std::cout << "Skip to missing frame" << std::endl;
}

void Table::on_current_frame_changed(int value)
{
    std::cout << "current_frame changed" << std::endl;
}

void Table::on_video_display_label_right_clicked(const QPointF& point)
{
    std::cout << "Coordinates recieved" << std::endl;
}

void Table::on_coordinates_requested(int current_frame, int tail_length)
{
    std::cout << "Send coordinates" << std::endl;
}

void Table::on_coordinate_ready(const Coordinate& coordinate)
{
    std::cout << "Received coordinates" << std::endl;
}

void Table::on_sample_id_changed(int index, const QString& id)
{
    if (!active_dataset_)
        return;

    active_dataset_->set_sample_id(id, index);
    std::cout << "New header id: " << index << std::endl;
    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);
}
