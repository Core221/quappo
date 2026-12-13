#include "quappo/table/dataset_manager.hpp"

DatasetManager::DatasetManager() : dataset_io_(new DatasetIO), auto_id_(false) {}

Dataset *DatasetManager::get_dataset(const std::string &id) {
    std::unordered_map<std::string, Dataset>::iterator it = datasets_.find(id);

    if (it == datasets_.end()) {
        return nullptr;
    }

    return &it->second;
}

const Dataset *DatasetManager::get_dataset(const std::string &id) const {
    std::unordered_map<std::string, Dataset>::const_iterator it = datasets_.find(id);

    if (it == datasets_.end()) {
        return nullptr;
    }

    return &it->second;
}

Dataset *DatasetManager::get_active_dataset() {
    return get_dataset(active_dataset_id_);
}

const Dataset *DatasetManager::get_active_dataset() const {
    return get_dataset(active_dataset_id_);
}

void DatasetManager::set_active_dataset(const std::string &id) {
    if (get_dataset(id) == nullptr) {
        return;
    }

    active_dataset_id_ = id;
}

bool DatasetManager::create_dataset(const std::string &id) {
    if (get_dataset(id) != nullptr) {
        return false;
    }

    auto [it, inserted] = datasets_.emplace(id, Dataset(id));

    if (!inserted) {
        return false;
    }

    if (!auto_id_) {
        it->second.add_sample("Default_Sample1");
        return true;
    }

    const std::string filename = std::filesystem::path(id).stem().string();

    std::stringstream ss(filename);
    std::string sample_id;

    while (std::getline(ss, sample_id, '_')) {
        if (!sample_id.empty()) {
            it->second.add_sample(sample_id);
        }
    }

    if (it->second.sample_count() == 0) {
        it->second.add_sample("Default_Sample1");
    }

    return true;
}

std::pair<std::string, int> DatasetManager::find_next_missing_frame(int current_frame) {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return {"", -1};
    }

    const int frame_count = dataset->frame_count();

    if (frame_count == 0) {
        return {"", -1};
    }

    current_frame = std::clamp(current_frame, 0, frame_count - 1);

    for (int i = 0; i < frame_count; ++i) {
        const int frame = (current_frame + 1 + i) % frame_count;

        const std::map<std::string, cv::Point2f> coordinates = dataset->coordinate(frame);

        for (const std::pair<const std::string, cv::Point2f> &coordinate : coordinates) {
            if (std::isnan(coordinate.second.x) || std::isnan(coordinate.second.y)) {
                return {coordinate.first, frame};
            }
        }
    }

    return {"", -1};
}

bool DatasetManager::set_coordinate(const std::string &sample_id, int frame, const cv::Point2f &point) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return false;
    }

    const int sample_index = dataset->sample_index(sample_id);

    if (sample_index < 0) {
        return false;
    }

    Sample &sample = dataset->sample(sample_index);

    return sample.set_coordinate(frame, point, true);
}

int DatasetManager::get_sample_index(const std::string &sample_id) const {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return -1;
    }

    return dataset->sample_index(sample_id);
}

int DatasetManager::get_missing_count() const {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return 0;
    }

    return dataset->missing_count();
}

std::map<std::string, std::vector<cv::Point2f>> DatasetManager::get_coordinates(int current_frame, int tail_length) const {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr || current_frame < 0 || tail_length <= 0) {
        return {};
    }

    const int start = std::max(0, current_frame - tail_length);
    const int count = current_frame - start + 1;

    std::vector<int> frames(count);
    std::iota(frames.begin(), frames.end(), start);

    return dataset->coordinates(frames);
}

bool DatasetManager::set_coordinates(const std::string &video_id, int frame, const std::map<std::string, cv::Point2f> &coordinates) {
    Dataset *dataset = get_dataset(video_id);

    if (dataset == nullptr || frame < 0) {
        return false;
    }

    for (const auto &pair : coordinates) {
        if (dataset->contains_sample(pair.first)) {
            dataset->set_coordinate(pair.first, frame, pair.second);
        }
    }

    return true;
}

bool DatasetManager::is_active_dataset(const std::string &id) const {
    return active_dataset_id_ == id;
}

int DatasetManager::get_missing_count(const std::string &id) const {
    const Dataset *dataset = get_dataset(id);

    if (dataset == nullptr) {
        return 0;
    }

    return dataset->missing_count();
}

bool DatasetManager::change_sample_id(int index, const std::string &id) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr || index < 0 || index >= dataset->sample_count()) {
        return false;
    }

    std::unordered_set<std::string> existing_ids;

    for (const Sample &sample : dataset->samples()) {
        if (sample.id() != dataset->sample(index).id()) {
            existing_ids.insert(sample.id());
        }
    }

    std::string unique_id = id;

    for (int counter = 1; existing_ids.count(unique_id); ++counter) {
        unique_id = id + " (" + std::to_string(counter) + ")";
    }

    dataset->sample(index).set_id(unique_id);

    return true;
}

std::string DatasetManager::get_next_default_sample_id() const {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return "Default_Sample1";
    }

    const std::vector<std::string> ids = dataset->sample_ids();

    int counter = 1;

    while (true) {
        const std::string id = "Default_Sample" + std::to_string(counter);

        if (std::find(ids.begin(), ids.end(), id) == ids.end()) {
            return id;
        }

        ++counter;
    }
}

bool DatasetManager::add_sample(int index, bool place_right) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return false;
    }

    if (place_right) {
        ++index;
    }

    if (index < 0 || index > dataset->sample_count()) {
        return false;
    }

    const std::string id = get_next_default_sample_id();

    dataset->insert_sample(id, index);

    return true;
}

bool DatasetManager::remove_sample(int index) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr || index < 0 || index >= dataset->sample_count()) {
        return false;
    }

    dataset->remove_sample(index);

    if (dataset->sample_count() == 0) {
        dataset->add_sample("Default_Sample1");
    }

    return true;
}

void DatasetManager::clear_coordinates() {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return;
    }

    dataset->clear_coordinates();
}

bool DatasetManager::load_csv(const std::string &path) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return false;
    }

    const std::string dataset_id = dataset->id();

    Dataset loaded_dataset = dataset_io_->import_csv(path);
    loaded_dataset.set_id(dataset_id);

    *dataset = std::move(loaded_dataset);

    return true;
}

bool DatasetManager::save_csv(const std::string &path) {
    const Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return false;
    }

    return dataset_io_->export_csv(*dataset, path);
}

bool DatasetManager::set_total_frames(int total_frames) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr || total_frames < 0) {
        return false;
    }

    if (dataset->frame_count() < total_frames) {
        dataset->resize(total_frames);
    }

    return true;
}

bool DatasetManager::set_fps(double fps) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr || fps <= 0.0) {
        return false;
    }

    std::vector<double> times(dataset->frame_count());

    for (int i = 0; i < static_cast<int>(times.size()); ++i) {
        times[i] = static_cast<double>(i) / fps;
    }

    dataset->set_times(times);

    return true;
}

void DatasetManager::clear_table_cells(const std::map<std::string, std::vector<int>> &frames) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return;
    }

    for (const auto &pair : frames) {
        dataset->remove_coordinates(pair.first, pair.second);
    }
}

std::vector<Dataset> DatasetManager::get_datasets() const {
    std::vector<Dataset> result;
    result.reserve(datasets_.size());

    for (const auto &entry : datasets_) {
        result.push_back(entry.second);
    }

    return result;
}

void DatasetManager::make_coordinates_manually(const std::map<std::string, std::vector<int>> &frames) {
    Dataset *dataset = get_active_dataset();

    if (dataset == nullptr) {
        return;
    }

    for (const auto &pair : frames) {
        Sample *sample = dataset->sample(pair.first);

        if (sample == nullptr) {
            continue;
        }

        for (int frame : pair.second) {
            if (frame >= 0 && frame < sample->size()) {
                sample->set_write_protected(frame, true);
            }
        }
    }
}

void DatasetManager::set_auto_id(bool enabled) {
    auto_id_ = enabled;
}

bool DatasetManager::get_auto_id() const {
    return auto_id_;
}