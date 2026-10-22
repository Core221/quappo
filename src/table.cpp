#include "quappo/table.hpp"
#include <iostream>

Table::Table(QObject* parent): 
    QAbstractTableModel(parent),
    active_dataset_(nullptr),
    dataset_io_(new DatasetIO()),
    auto_id_(true)
{
    
}



//Abstract table view
int Table::rowCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    if (active_dataset_ == nullptr)
    {
        return 0;
    }
    return static_cast<int>(active_dataset_->get_times().size());
}

int Table::columnCount(const QModelIndex& parent) const
{
    Q_UNUSED(parent);
    if (active_dataset_ == nullptr)
    {
        return 0;
    }
    return 2 + static_cast<int>(active_dataset_->get_samples().size());
}

QVariant Table::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || active_dataset_ == nullptr )
    {
        return {};
    }

    const int row = index.row();
    const int column = index.column();

    if (role == Qt::FontRole  && column >= 2) 
    {
        const Sample& sample = active_dataset_->get_samples()[column - 2];
        if (row < static_cast<int>(sample.size()) && sample.get_manually_set(row)) {
            QFont font;
            font.setBold(true);
            return font;
        }
    }

    if(role == Qt::DisplayRole)
    {
        if (column == 0)
        {
            return row;
        }

        if (column == 1)
        {
            return active_dataset_->get_time(row);
        }

        const int sample_index = column - 2;
        const std::vector<Sample>& samples = active_dataset_->get_samples();
        if (sample_index < 0 || sample_index >= static_cast<int>(samples.size()))
        {
            return {};
        }

        const Sample& sample = samples[sample_index];
        if (row >= static_cast<int>(sample.size()))
        {
            return {};
        }
        const QPoint& coordinate = sample.get_coordinate(row).toPoint();
        if(std::isnan(coordinate.x()) || std::isnan(coordinate.y())){
            std::cout << "Nan found!" << std::endl;
            return QString("(NaN, NaN)");
        }
        return QString("(%1, %2)").arg(coordinate.x()).arg(coordinate.y());
    }    
    return {};
}

QVariant Table::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
    {
        return {};
    }

    if (orientation == Qt::Horizontal)
    {
        if (section == 0)
        {
            return "Frame";
        }

        if (section == 1)
        {
            return "Time";
        }

        if (active_dataset_ == nullptr)
        {
            return {};
        }

        const auto& samples = active_dataset_->get_samples();
        const int sample_index = section - 2;

        if (sample_index >= static_cast<int>(samples.size()))
        {
            return {};
        }

        return samples[sample_index].get_id();
    }

    return section;
}


//Callback slots
void Table::on_video_folder_changed(const QString& text)
{
    beginResetModel();
    QDir dir(text);
    const QFileInfoList video_files = dir.entryInfoList(QStringList() << "*.mp4", QDir::Files | QDir::Readable, QDir::Name);
    for (const QFileInfo& file_info : video_files)
    {
        create_dataset(file_info.absoluteFilePath());
    }

    endResetModel();
}

void Table::on_video_path_changed(const QString& text)
{
    beginResetModel();
    if(create_dataset(text))
    {
        active_dataset_ = &datasets_.back();
    }else{
        active_dataset_ = get_dataset(text);
    }
    endResetModel();
}

void Table::on_skip_to_missing_frame_button_clicked()
{
    if (active_dataset_ == nullptr){
        return;
    }
    for (int frame = 0; frame < static_cast<int>(active_dataset_->get_times().size()); frame++)
    {
        const QHash<QString, QPointF> coordinates = active_dataset_->get_coordinate(frame);
        for (auto it = coordinates.cbegin(); it != coordinates.cend(); it++)
        {
            const QPointF& point = it.value();
            if ((point.x() == 0.0 && point.y() == 0.0) || std::isnan(point.x()) || std::isnan(point.y()))
            {
                emit skip_to_missing_frame(it.key(), frame);
                return;
            }
        }
    }
}

void Table::on_video_display_label_right_clicked(const QString& sample_id, const int current_frame, const QPointF& point)
{
    if (active_dataset_ == nullptr)
        return;

    std::vector<Sample>& samples = active_dataset_->get_samples();
    for (int i = 0; i < static_cast<int>(samples.size()); ++i)
    {
        if (samples[i].get_id() == sample_id)
        {
            samples[i].add_coordinate(current_frame, point, true);
            const QModelIndex index = createIndex(current_frame, i + 2);
            emit dataChanged(index, index, {Qt::DisplayRole});
            return;
        }
    }
}

void Table::on_coordinates_requested(int current_frame, int tail_length)
{
    if (active_dataset_ == nullptr || current_frame < 0 || tail_length <= 0)
    {
        return;
    }
    
    const int start = std::max(0, current_frame - tail_length + 1);
    const int count = current_frame - start + 1;

    std::vector<int> frames(count);
    std::iota(frames.begin(), frames.end(), start);

    std::vector<QPointF> coordinates = active_dataset_->get_coordinate_points(frames);
    QVector<QPointF> result(coordinates.begin(), coordinates.end());
    emit coordinates_ready(result);
}

void Table::on_coordinate_ready(const QString& video_id, int frame, const QHash<QString, QPointF>& coordinates)
{
    Dataset* dataset = get_dataset(video_id);
    
    if(dataset == nullptr){
        return;
    }
    for(auto it = coordinates.cbegin(); it != coordinates.cend(); ++it)
    {
        dataset->add_coordinate(it.key(), frame, it.value(), false);
    }
    if(dataset == active_dataset_ && !coordinates.isEmpty())
    {
        const int first_column = 2;
        const int last_column = columnCount() - 1;
        emit dataChanged(index(frame, first_column), index(frame, last_column), {Qt::DisplayRole});
    }
}

void Table::on_sample_id_changed(int index, const QString& id)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }
    std::vector<Sample>& samples = active_dataset_->get_samples();
    if (index < 0 || index >= static_cast<int>(samples.size()))
    {
        return;
    }
    samples[index].set_id(id);
    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);
    emit sample_id_table_changed(active_dataset_->get_id(), active_dataset_->get_sample_ids());
}

void Table::on_clear_csv_button_changed()
{
    if (active_dataset_ == nullptr)
        return;

    beginResetModel();
    std::vector<Sample>& samples = active_dataset_->get_samples();
    emit dataset_cleared_changed(active_dataset_->get_id());
    for (Sample& sample : samples)
    {
        for (int frame = 0; frame < static_cast<int>(sample.size()); ++frame){
            sample.add_coordinate(frame, QPointF(0.0, 0.0), false);
        }
    }

    endResetModel();
}

void Table::on_load_csv_button_changed(const QString& text)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }
    const QString dataset_id = active_dataset_->get_id();
    Dataset loaded_dataset = dataset_io_->import_csv(text);
    loaded_dataset.set_id(dataset_id);

    beginResetModel();
    *active_dataset_ = std::move(loaded_dataset);
    endResetModel();
}

void Table::on_save_csv_button_changed(const QString& text)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }
    emit save_csv_status_changed(dataset_io_->export_csv(*active_dataset_, text));
}

void Table::on_total_frames_changed(const int total_frames)
{

    if (active_dataset_ == nullptr || total_frames < 0)
    {
        return;
    }
    if (active_dataset_->size() < static_cast<std::size_t>(total_frames))
    {
        active_dataset_->set_size(static_cast<std::size_t>(total_frames));
    }
}

void Table::on_fps_changed(const double fps)
{
    if (active_dataset_ == nullptr || fps <= 0.0)
    {
        return;
    }
    beginResetModel();
    std::vector<double>& times = active_dataset_->get_times();
    for (std::size_t i = 0; i < times.size(); ++i)
    {
        times[i] = static_cast<double>(i) / fps;
    }
    
    endResetModel();
}

void Table::on_clear_table_cells_changed(const QHash<QString, QVector<int>>& frames)
{
    if (active_dataset_ == nullptr)
        return;

    for (auto it = frames.cbegin(); it != frames.cend(); ++it)
    {
        Sample* sample = active_dataset_->get_sample(it.key());
        if (sample == nullptr){
            continue;

        }
        for (const int frame : it.value())
        {
            if (frame >= 0 && frame < static_cast<int>(sample->size())){
                sample->add_coordinate(frame, QPointF(0.0, 0.0), false);
            }
        }
    }
    emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1));
}

void Table::on_tracker_requests_datasets_changed(bool all_videos_selected)
{
    if(all_videos_selected){
        emit table_datasets_to_tracker_changed(get_datasets());
    }else{
        emit table_datasets_to_tracker_changed(std::vector<Dataset>{*active_dataset_});
    }    
}

void Table::on_make_coordinates_manually(const QHash<QString, QVector<int>>& frames)
{
    if (active_dataset_ == nullptr)
        return;

    for (auto it = frames.cbegin(); it != frames.cend(); ++it)
    {
        Sample* sample = active_dataset_->get_sample(it.key());
        if (sample == nullptr){
            continue;

        }
        for (const int frame : it.value())
        {
            if (frame >= 0 && frame < static_cast<int>(sample->size())){
                sample->set_manually(frame, true);
            }
        }
    }
    emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1));
}

//GETTER UND SETTER

Dataset* Table::get_dataset(const QString& id)
{
    for (Dataset& dataset : datasets_)
    {
        if (dataset.get_id() == id)
        {
            return &dataset;
        }
    }
    return nullptr;
}

Dataset* Table::get_dataset(std::size_t index)
{
    if (index >= datasets_.size())
    {
        return nullptr;
    }
    return &datasets_[index];
}

std::vector<Dataset>& Table::get_datasets()
{
    return datasets_;
}

const std::vector<Dataset>& Table::get_datasets() const
{
    return datasets_;
}

bool Table::create_dataset(const QString& id)
{
    if (get_dataset(id) == nullptr)
    {
        datasets_.emplace_back(id);
        if (auto_id_)
        {
            QFileInfo file_info(id);
            const QStringList sample_ids = file_info.completeBaseName().split('_');
            for (const QString& sample_id : sample_ids)
            {
                datasets_.back().add_sample(sample_id);
            }
            emit sample_id_table_changed(id, datasets_.back().get_sample_ids());
        }
        return true;
    }
    return false;
}

