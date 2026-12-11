#include "quappo/table/table.hpp"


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
        const cv::Point2f& coordinate(sample.get_coordinate(row));
        if(std::isnan(coordinate.x) || std::isnan(coordinate.y)){
            return QString("(NaN, NaN)");
        }
        return QString("(%1, %2)").arg(std::round(coordinate.x)).arg(std::round(coordinate.y));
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

        return QString::fromStdString(samples[sample_index].get_id());
    }

    return section;
}


//Callback slots
void Table::on_video_folder_changed(const std::string& text)
{
    beginResetModel();
    QDir dir(QString::fromStdString(text));
    const QFileInfoList video_files = dir.entryInfoList(QStringList() << "*.mp4", QDir::Files | QDir::Readable, QDir::Name);
    if(video_files.empty()){
        return;
    }
    for (const QFileInfo& file_info : video_files)
    {
        create_dataset(file_info.absoluteFilePath().toStdString());
    }
    endResetModel();
}

void Table::on_video_path_changed(const std::string& text)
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

void Table::on_skip_to_missing_frame_button_clicked(int current_frame)
{
    if (active_dataset_ == nullptr){
        return;
    }

    const int frame_count = static_cast<int>(active_dataset_->get_times().size());
    if (frame_count == 0){
        return;
    }

    current_frame = std::clamp(current_frame, 0, frame_count - 1);
    for (int i = 0; i < frame_count; i++)
    {
        const int frame = (current_frame + i) % frame_count;
        const auto coordinates = active_dataset_->get_coordinate(frame);
        for (const auto& [sample_id, point] : coordinates)
        {
            if (std::isnan(point.x) || std::isnan(point.y))
            {
                emit skip_to_missing_frame(sample_id, frame);
                return;
            }
        }
    }
}

void Table::on_video_display_label_right_clicked(const std::string& sample_id, const int current_frame, const cv::Point2f& point)
{
    if (active_dataset_ == nullptr){
        return;
    }

    std::vector<Sample>& samples = active_dataset_->get_samples();
    for (int i = 0; i < static_cast<int>(samples.size()); i++)
    {
        if (samples[i].get_id() == sample_id)
        {
            if(samples[i].get_manually_set(current_frame)){
                return;
            }
            samples[i].add_coordinate(current_frame, point, true);
            const QModelIndex index = createIndex(current_frame, i + 2);
            emit dataChanged(index, index, {Qt::DisplayRole});
            emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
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

    const int start = std::max(0, current_frame - tail_length);
    const int count = current_frame - start + 1;

    std::vector<int> frames(count);
    std::iota(frames.begin(), frames.end(), start);

    const std::map<std::string, std::vector<cv::Point2f>> coordinates = active_dataset_->get_coordinates(frames);

    std::map<std::string, std::vector<QPointF>> result;

    for (const std::pair<const std::string, std::vector<cv::Point2f>>& entry : coordinates)
    {
        std::vector<QPointF>& converted_points = result[entry.first];
        converted_points.reserve(entry.second.size());

        for (const cv::Point2f& point : entry.second)
        {
            if (std::isfinite(point.x) && std::isfinite(point.y))
            {
                converted_points.emplace_back(point.x, point.y);
            }
        }
    }

    emit coordinates_ready(result);
}

void Table::on_coordinate_ready(const std::string& video_id, int frame, const std::map<std::string, cv::Point2f>& coordinates)
{
    Dataset* dataset = get_dataset(video_id);
    
    if(dataset == nullptr){
        return;
    }
    for(const std::pair<const std::string, cv::Point2f>& pair: coordinates)
    {
        if(dataset->sample_id_exist(pair.first)){
            dataset->add_coordinate(pair.first, frame, pair.second);
        }
        
    }

    if(dataset == active_dataset_ && !coordinates.empty())
    {
        const int first_column = 2;
        const int last_column = columnCount() - 1;
        emit dataChanged(index(frame, first_column), index(frame, last_column), {Qt::DisplayRole});
        emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
    }
}

void Table::on_sample_id_changed(int index, const std::string& id)
{
    if (active_dataset_ == nullptr){
        return;
    }
        

    std::vector<Sample>& samples = active_dataset_->get_samples();

    if (index < 0 || index >= static_cast<int>(samples.size())){
        return;
    }
       

    std::unordered_set<std::string> existing_ids;

    for (std::size_t i = 0; i < samples.size(); ++i)
    {
        if (static_cast<int>(i) != index){
            existing_ids.insert(samples[i].get_id());
        }
    }

    std::string unique_id = id;

    for (int counter = 1; existing_ids.count(unique_id); ++counter)
    {
        unique_id = id + " (" + std::to_string(counter) + ")";
    }

    samples[index].set_id(unique_id);

    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);
    emit sample_id_table_changed(active_dataset_->get_id(), active_dataset_->get_sample_ids());
}

std::string Table::get_next_default_sample_id() const
{
    int counter = 1;
    std::vector<std::string> sample_ids = active_dataset_->get_sample_ids();

    while (true)
    {
        const std::string id = "Default_Sample" + std::to_string(counter);

        if (std::find(sample_ids.begin(), sample_ids.end(), id) == sample_ids.end()){
            return id;
        }
        counter++;
    }
}

void Table::on_sample_added_changed(int index, bool place_right)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }
    if(place_right){
        index+=1;
    }
    const std::string id = get_next_default_sample_id();
    active_dataset_->add_sample(id, index);

    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);
    emit sample_id_table_changed(active_dataset_->get_id(), active_dataset_->get_sample_ids());
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

void Table::on_sample_removed_changed(int index)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }    
    active_dataset_->remove_sample(index);

    if(active_dataset_->size() == 0)
    {
        active_dataset_->add_sample("Default_Sample1");
    }
    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);
    emit sample_id_table_changed(active_dataset_->get_id(), active_dataset_->get_sample_ids());
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

void Table::on_clear_csv_button_changed()
{
    if (active_dataset_ == nullptr){
        return;
    }
    
    beginResetModel();
    std::vector<Sample>& samples = active_dataset_->get_samples();
    for (Sample& sample : samples)
    {
        for (int frame = 0; frame < static_cast<int>(sample.size()); frame++){
            sample.add_coordinate(frame, cv::Point2f(std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::quiet_NaN()), false);
        }
    }
    endResetModel();
    emit dataset_cleared_changed(active_dataset_->get_id());
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

void Table::on_load_csv_button_changed(const std::string& text)
{
    if (active_dataset_ == nullptr)
    {
        return;
    }
    const std::string dataset_id = active_dataset_->get_id();
    Dataset loaded_dataset = dataset_io_->import_csv(text);
    loaded_dataset.set_id(dataset_id);

    beginResetModel();
    *active_dataset_ = std::move(loaded_dataset);
    endResetModel();
}

void Table::on_save_csv_button_changed(const std::string& text)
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
    
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

void Table::on_fps_changed(const double fps)
{
    if (active_dataset_ == nullptr || fps <= 0.0)
    {
        return;
    }
    beginResetModel();
    std::vector<double>& times = active_dataset_->get_times();
    for(std::size_t i = 0; i < times.size(); i++)
    {
        times[i] = static_cast<double>(i) / fps;
    }
    
    endResetModel();
}

void Table::on_clear_table_cells_changed(const std::map<std::string, std::vector<int>>& frames)
{
    if (active_dataset_ == nullptr)
        return;

    for(const std::pair<const std::string, std::vector<int>>& pair: frames)
    {
        Sample* sample = active_dataset_->get_sample(pair.first);
        if (sample == nullptr){
            continue;
        }
        for(const int frame : pair.second)
        {
            if (frame >= 0 && frame < static_cast<int>(sample->size())){
                sample->add_coordinate(frame, cv::Point2f(std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::quiet_NaN()), false);
            }
        }
    }
    emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1));
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

void Table::on_tracker_request_datasets_changed(){
    emit table_datasets_to_tracker_changed(get_datasets());
}

void Table::on_tracker_request_dataset_changed(const std::string& id){
    emit table_datasets_to_tracker_changed({*get_dataset(id)});
}

void Table::on_make_coordinates_manually(const std::map<std::string, std::vector<int>>& frames)
{
    if (active_dataset_ == nullptr)
        return;

    for(const std::pair<const std::string, std::vector<int>>& pair: frames)
    {
        Sample* sample = active_dataset_->get_sample(pair.first);
        if (sample == nullptr){
            continue;
        }
        for(const int frame : pair.second)
        {
            if (frame >= 0 && frame < static_cast<int>(sample->size())){
                sample->set_manually(frame, true);
            }
        }
    }
    emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1));
    emit missing_data_count_changed(active_dataset_->count_missing_coordinates());
}

//GETTER UND SETTER

Dataset* Table::get_dataset(const std::string& id)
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

bool Table::create_dataset(const std::string& id)
{
    if (get_dataset(id) == nullptr)
    {
        datasets_.emplace_back(id);
        if (auto_id_)
        {
            QFileInfo file_info(QString::fromStdString(id));
            const QStringList sample_ids = file_info.completeBaseName().split('_');
            for (const QString& sample_id : sample_ids)
            {
                datasets_.back().add_sample(sample_id.toStdString());
            }
            emit sample_id_table_changed(id, datasets_.back().get_sample_ids());
        }
        return true;
    }
    return false;
}


