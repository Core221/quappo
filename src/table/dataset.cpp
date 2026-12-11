#include "quappo/table/dataset.hpp"

Dataset::Dataset()
{
}

Dataset::Dataset(const std::string& id): 
    id_(id)
{
}

Dataset::Dataset(std::size_t size): 
    samples_(size),
    times_(size)
{
}

Dataset::Dataset(const std::string& id, std::size_t size): 
    samples_(size),
    times_(size),
    id_(id)
{
}

std::size_t Dataset::size() const
{
    return samples_.size();
}

const std::string& Dataset::get_id() const
{
    return id_;
}

void Dataset::set_id(const std::string& id)
{
    id_ = id;
}

void Dataset::set_size(std::size_t size)
{
    times_.resize(size);

    for (Sample& sample : samples_)
    {
        sample.set_size(size);
    }
}

std::map<std::string, cv::Point2f> Dataset::get_coordinate(int frame) const
{
    std::map<std::string, cv::Point2f> result;
    for (const Sample& sample : samples_)
    {
        result[sample.get_id()] = sample.get_coordinate(frame);
    }
    return result;
}

std::map<std::string, std::vector<cv::Point2f>> Dataset::get_coordinates(const std::vector<int>& frames) const
{
    std::map<std::string, std::vector<cv::Point2f>> result;
    for (const Sample& sample : samples_)
    {
        result[sample.get_id()] = sample.get_coordinates(frames);
    }
    return result;
}

std::vector<cv::Point2f> Dataset::get_coordinate_points(const std::vector<int>& frames) const
{
    std::vector<cv::Point2f> result;
    for (const Sample& sample : samples_)
    {
        std::vector<cv::Point2f> coordinates = sample.get_coordinates(frames);
        result.insert(result.end(), std::make_move_iterator(coordinates.begin()), std::make_move_iterator(coordinates.end()));
    }
    return result;
}



cv::Point2f Dataset::get_coordinate_from_sample(const std::string& id, int frame) const
{
    for (const Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            return sample.get_coordinate(frame);
        }
    }
    return cv::Point2f();
}

std::vector<cv::Point2f> Dataset::get_coordinates_from_sample(const std::string& id, const std::vector<int>& frames) const
{
    for (const Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            return sample.get_coordinates(frames);
        }
    }
    return {};
}

void Dataset::add_coordinate(const std::string& id, int frame, const cv::Point2f& coordinates)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.add_coordinate(frame, coordinates);
            return;
        }
    }

    // Sample does not exist
    Sample sample(id);
    sample.add_coordinate(frame, coordinates);
    samples_.push_back(sample);
}

void Dataset::add_coordinate(const std::string& id, int frame, const cv::Point2f& coordinates, bool manually_set)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.add_coordinate(frame, coordinates, manually_set);
            return;
        }
    }

    // Sample does not exist
    Sample sample(id);
    sample.add_coordinate(frame, coordinates, manually_set);
    samples_.push_back(sample);
}

void Dataset::add_coordinates(const std::string& id, const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.add_coordinates(frames, coordinates);
            return;
        }
    }

    // Sample does not exist
    Sample sample(id);
    sample.add_coordinates(frames, coordinates);
    samples_.push_back(sample);
}

void Dataset::add_coordinates(const std::string& id, const std::vector<int>& frames, const std::vector<cv::Point2f>& coordinates, const std::vector<bool>& manually_set)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.add_coordinates(frames, coordinates, manually_set);
            return;
        }
    }

    // Sample does not exist
    Sample sample(id);
    sample.add_coordinates(frames, coordinates, manually_set);
    samples_.push_back(sample);
}

void Dataset::add_coordinate(const std::map<std::string, cv::Point2f>& coordinates, int frame)
{
    for(const std::pair<const std::string, cv::Point2f>& pair: coordinates)
    {
        add_coordinate(pair.first, frame, pair.second);
    }
}

void Dataset::add_coordinate(const std::map<std::string, cv::Point2f>& coordinates, int frame, bool manually_set)
{
    for(const std::pair<const std::string, cv::Point2f>& pair: coordinates)
    {
        add_coordinate(pair.first, frame, pair.second, manually_set);
    }
}

void Dataset::add_coordinate(const std::map<std::string, std::vector<cv::Point2f>>& coordinates, const std::vector<int>& frames)
{
    for(const std::pair<const std::string, std::vector<cv::Point2f>>& pair: coordinates)
    {
        add_coordinates(pair.first, frames, pair.second);
    }
}

void Dataset::add_coordinate(const std::map<std::string, std::vector<cv::Point2f>>& coordinates, const std::vector<int>& frames, const std::vector<bool>& manually_set)
{
    for(const std::pair<const std::string, std::vector<cv::Point2f>>& pair: coordinates)
    {
        add_coordinates(pair.first, frames, pair.second, manually_set);
    }
}

void Dataset::remove_coordinate(const std::string& id, int frame)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.remove_coordinate(frame);
            return;
        }
    }
}

void Dataset::remove_coordinates(const std::string& id, const std::vector<int>& frames)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            sample.remove_coordinates(frames);
            return;
        }
    }
}

void Dataset::remove_coordinate(int frame)
{
    for (Sample& sample : samples_)
    {
        sample.remove_coordinate(frame);
    }
}

void Dataset::remove_coordinates(const std::vector<int>& frames)
{
    for (Sample& sample : samples_)
    {
        sample.remove_coordinates(frames);
    }
}


Sample* Dataset::get_sample(const std::string& id)
{
    for (Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            return &sample;
        }
    }
    return nullptr;
}

void Dataset::add_sample(const std::string& id)
{
    if (sample_id_exist(id))
    {
        //TODO Add logic to rename id or other handling
        return;
    }
    if(times_.size()!=0){
        samples_.emplace_back(id, times_.size());
    }else{
        samples_.emplace_back(id);
    }
    
}

void Dataset::add_sample(const std::string& id, int index)
{
    if (sample_id_exist(id))
    {
        //TODO Add logic to rename id or other handling
        return;
    }
    if (index < 0 || index > static_cast<int>(samples_.size())){
        return;
    }
    if(times_.size()!=0){
        samples_.insert(samples_.begin() + index, Sample{id, times_.size()});
    }else{
        samples_.insert(samples_.begin() + index, Sample{id});
    }
}

void Dataset::remove_sample(const std::string& id)
{
    std::vector<Sample>::iterator it = std::find_if(samples_.begin(), samples_.end(), [&id](const Sample& sample){return sample.get_id() == id;});

    if (it != samples_.end()){
        samples_.erase(it);
    }
}

void Dataset::remove_sample(int index)
{
    if (index < 0 || index >= static_cast<int>(samples_.size()))
    {
        return;
    }
    samples_.erase(samples_.begin() + index);
}

bool Dataset::sample_id_exist(const std::string& id) const
{
    return std::find_if(samples_.begin(), samples_.end(), [&id](const Sample& sample){return sample.get_id() == id;}) != samples_.end();
}

const std::vector<Sample>& Dataset::get_samples() const
{
    return samples_;
}

std::vector<Sample>& Dataset::get_samples()
{
    return samples_;
}

void Dataset::add_time(int frame, double time)
{
    if (frame < 0)
    {
        return;
    }
    if (static_cast<std::size_t>(frame) >= times_.size())
    {
        const std::size_t new_size = static_cast<std::size_t>(frame) + 1;
        times_.resize(new_size, std::numeric_limits<double>::quiet_NaN());
        for (Sample& sample : samples_)
        {
            if (sample.size() < new_size)
            {
                sample.set_size(new_size);
            }
        }
    }
    times_[frame] = time;
}

double Dataset::get_time(int frame) const
{
    if (frame < 0 || static_cast<std::size_t>(frame) >= times_.size())
    {
        return 0.0;
    }
    return times_[frame];
}

const std::vector<double>& Dataset::get_times() const
{
    return times_;
}

std::vector<double>& Dataset::get_times()
{
    return times_;
}

std::vector<std::string> Dataset::get_sample_ids()
{
    std::vector<std::string> sample_ids;
    sample_ids.reserve(samples_.size());
    for (const Sample& sample : samples_)
    {
        sample_ids.push_back(sample.get_id());
    }
    return sample_ids;
}

const std::vector<std::string> Dataset::get_sample_ids() const
{
    std::vector<std::string> sample_ids;
    sample_ids.reserve(samples_.size());
    for (const Sample& sample : samples_)
    {
        sample_ids.push_back(sample.get_id());
    }
    return sample_ids;
}


void Dataset::set_sample_ids(std::vector<std::string> sample_ids)
{
    samples_.clear();
    samples_.reserve(sample_ids.size());
    for (const std::string& id : sample_ids)
    {
        add_sample(id);
    }
}

std::size_t Dataset::count_missing_coordinates() const
{
    if(samples_.empty()){
        return 0;
    }
    std::size_t count = 0;
    for (const Sample& sample : samples_)
    {
        count += sample.get_missing_coordinates();
    }
    return count;
}