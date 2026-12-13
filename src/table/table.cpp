#include "quappo/table/table.hpp"

Table::Table(QObject *parent) : QAbstractTableModel(parent), dataset_manager_(new DatasetManager) {

    dataset_manager_->set_auto_id(true);
}

// Abstract table view
int Table::rowCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);

    const Dataset *dataset = dataset_manager_->get_active_dataset();

    if (dataset == nullptr) {
        return 0;
    }

    return static_cast<int>(dataset->frame_count());
}

int Table::columnCount(const QModelIndex &parent) const {
    Q_UNUSED(parent);

    const Dataset *dataset = dataset_manager_->get_active_dataset();

    if (dataset == nullptr) {
        return 0;
    }

    return static_cast<int>(dataset->sample_count()) + 2;
}

QVariant Table::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || dataset_manager_->get_active_dataset() == nullptr) {
        return {};
    }

    const int row = index.row();
    const int column = index.column();

    if (row < 0 || row >= rowCount() || column < 0 || column >= columnCount()) {
        return {};
    }

    if (column >= 2) {
        const Sample &current = dataset_manager_->get_active_dataset()->sample(static_cast<std::size_t>(column - 2));

        if (role == Qt::FontRole && current.is_write_protected(row)) {
            QFont font;
            font.setBold(true);
            return font;
        }

        if (role == Qt::DisplayRole) {
            const cv::Point2f &point = current.coordinate(row);

            if (std::isnan(point.x) || std::isnan(point.y)) {
                return QString("(NaN, NaN)");
            }

            return QString("(%1, %2)").arg(std::round(point.x)).arg(std::round(point.y));
        }
    }

    if (role == Qt::DisplayRole) {
        if (column == 0) {
            return row;
        }

        if (column == 1) {
            return dataset_manager_->get_active_dataset()->time(row);
        }
    }

    return {};
}

QVariant Table::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) {
        return {};
    }

    if (orientation == Qt::Horizontal) {
        if (section == 0) {
            return "Frame";
        }

        if (section == 1) {
            return "Time";
        }

        if (dataset_manager_->get_active_dataset() == nullptr) {
            return {};
        }

        const int sample_index = section - 2;

        if (sample_index < 0 || sample_index >= static_cast<int>(dataset_manager_->get_active_dataset()->sample_count())) {
            return {};
        }

        return QString::fromStdString(dataset_manager_->get_active_dataset()->sample(sample_index).id());
    }

    return section;
}

// Callback slots
void Table::on_video_folder_changed(const std::string &text) {
    beginResetModel();

    QDir dir(QString::fromStdString(text));

    const QFileInfoList video_files = dir.entryInfoList(QStringList() << "*.mp4", QDir::Files | QDir::Readable, QDir::Name);

    for (const QFileInfo &file_info : video_files) {
        dataset_manager_->create_dataset(file_info.absoluteFilePath().toStdString());
    }

    endResetModel();
}

void Table::on_video_path_changed(const std::string &text) {
    beginResetModel();

    dataset_manager_->create_dataset(text);
    dataset_manager_->set_active_dataset(text);

    endResetModel();
}

void Table::on_skip_to_missing_frame_button_clicked(int current_frame) {
    std::pair<std::string, int> result = dataset_manager_->find_next_missing_frame(current_frame);

    if (result.second < 0) {
        return;
    }

    emit skip_to_missing_frame(result.first, result.second);
}

void Table::on_video_display_label_right_clicked(const std::string &sample_id, int current_frame, const cv::Point2f &point) {
    const int sample_index = dataset_manager_->get_sample_index(sample_id);

    if (sample_index < 0) {
        return;
    }

    if (!dataset_manager_->set_coordinate(sample_id, current_frame, point)) {
        return;
    }

    const QModelIndex cell = index(current_frame, sample_index + 2);

    emit dataChanged(cell, cell, {Qt::DisplayRole, Qt::FontRole});

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}

void Table::on_coordinates_requested(int current_frame, int tail_length) {
    const auto coordinates = dataset_manager_->get_coordinates(current_frame, tail_length);

    std::map<std::string, std::vector<QPointF>> result;

    for (const auto &entry : coordinates) {
        std::vector<QPointF> &converted_points = result[entry.first];
        converted_points.reserve(entry.second.size());

        for (const cv::Point2f &point : entry.second) {
            if (std::isfinite(point.x) && std::isfinite(point.y)) {
                converted_points.emplace_back(point.x, point.y);
            }
        }
    }

    emit coordinates_ready(result);
}

void Table::on_coordinate_ready(const std::string &video_id, int frame, const std::map<std::string, cv::Point2f> &coordinates) {
    if (!dataset_manager_->set_coordinates(video_id, frame, coordinates)) {
        return;
    }

    if (dataset_manager_->is_active_dataset(video_id) && !coordinates.empty()) {
        emit dataChanged(index(frame, 2), index(frame, columnCount() - 1), {Qt::DisplayRole, Qt::FontRole});

        emit missing_data_count_changed(dataset_manager_->get_missing_count(video_id));
    }
}

void Table::on_sample_id_changed(int index, const std::string &id) {
    if (!dataset_manager_->change_sample_id(index, id)) {
        return;
    }

    const Dataset *dataset = dataset_manager_->get_active_dataset();

    emit headerDataChanged(Qt::Horizontal, index + 2, index + 2);

    emit sample_id_table_changed(dataset->id(), dataset->sample_ids());
}

void Table::on_sample_added_changed(int index, bool place_right) {
    if (!dataset_manager_->add_sample(index, place_right)) {
        return;
    }

    const Dataset *dataset = dataset_manager_->get_active_dataset();

    emit headerDataChanged(Qt::Horizontal, index + 2, columnCount() - 1);

    emit sample_id_table_changed(dataset->id(), dataset->sample_ids());

    emit missing_data_count_changed(dataset->missing_count());
}

void Table::on_sample_removed_changed(int index) {
    if (!dataset_manager_->remove_sample(index)) {
        return;
    }

    const Dataset *dataset = dataset_manager_->get_active_dataset();

    emit headerDataChanged(Qt::Horizontal, index + 2, columnCount() - 1);

    emit sample_id_table_changed(dataset->id(), dataset->sample_ids());

    emit missing_data_count_changed(dataset->missing_count());
}

void Table::on_clear_csv_button_changed() {
    if (dataset_manager_->get_active_dataset() == nullptr) {
        return;
    }

    const std::string dataset_id = dataset_manager_->get_active_dataset()->id();

    beginResetModel();

    dataset_manager_->clear_coordinates();

    endResetModel();

    emit dataset_cleared_changed(dataset_id);

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}

void Table::on_load_csv_button_changed(const std::string &text) {
    if (dataset_manager_->get_active_dataset() == nullptr) {
        return;
    }

    beginResetModel();

    const bool success = dataset_manager_->load_csv(text);

    endResetModel();

    if (!success) {
        return;
    }

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}

void Table::on_save_csv_button_changed(const std::string &text) {
    emit save_csv_status_changed(dataset_manager_->save_csv(text));
}

void Table::on_total_frames_changed(int total_frames) {
    const Dataset *dataset = dataset_manager_->get_active_dataset();

    if (dataset == nullptr || total_frames < 0) {
        return;
    }

    const bool needs_reset = dataset->frame_count() < total_frames;

    if (needs_reset) {
        beginResetModel();
    }

    dataset_manager_->set_total_frames(total_frames);

    if (needs_reset) {
        endResetModel();
    }

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}

void Table::on_fps_changed(double fps) {
    if (dataset_manager_->get_active_dataset() == nullptr || fps <= 0.0) {
        return;
    }

    beginResetModel();

    dataset_manager_->set_fps(fps);

    endResetModel();
}

void Table::on_clear_table_cells_changed(const std::map<std::string, std::vector<int>> &frames) {
    if (dataset_manager_->get_active_dataset() == nullptr) {
        return;
    }

    dataset_manager_->clear_table_cells(frames);

    if (rowCount() > 0 && columnCount() > 2) {
        emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1), {Qt::DisplayRole, Qt::FontRole});
    }

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}

void Table::on_tracker_request_datasets_changed() {
    emit table_datasets_to_tracker_changed(dataset_manager_->get_datasets());
}

void Table::on_tracker_request_dataset_changed(const std::string &id) {
    const Dataset *dataset = dataset_manager_->get_dataset(id);

    if (dataset == nullptr) {
        return;
    }

    emit table_datasets_to_tracker_changed({*dataset});
}

void Table::on_make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames) {
    if (dataset_manager_->get_active_dataset() == nullptr) {
        return;
    }

    dataset_manager_->make_coordinates_manually(frames);

    if (rowCount() > 0 && columnCount() > 2) {
        emit dataChanged(index(0, 2), index(rowCount() - 1, columnCount() - 1), {Qt::DisplayRole, Qt::FontRole});
    }

    emit missing_data_count_changed(dataset_manager_->get_missing_count());
}
