#include "quappo/dataset.hpp"

Dataset::Dataset()
{
}

Dataset::Dataset(const QString& id): 
    id_(id)
{
}

Dataset::Dataset(std::size_t size): 
    samples_(size),
    times_(size)
{
}

Dataset::Dataset(const QString& id, std::size_t size): 
    samples_(size),
    times_(size),
    id_(id)
{
}

std::size_t Dataset::size() const
{
    return samples_.size();
}

const QString& Dataset::get_id() const
{
    return id_;
}

void Dataset::set_id(const QString& id)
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

QHash<QString, QPointF> Dataset::get_coordinate(int frame) const
{
    QHash<QString, QPointF> result;
    result.reserve(samples_.size());

    for (const Sample& sample : samples_)
    {
        result.insert(sample.get_id(), sample.get_coordinate(frame));
    }

    return result;
}

QHash<QString, std::vector<QPointF>> Dataset::get_coordinates(const std::vector<int>& frames) const
{
    QHash<QString, std::vector<QPointF>> result;
    result.reserve(samples_.size());

    for (const Sample& sample : samples_)
    {
        result.insert(sample.get_id(), sample.get_coordinates(frames));
    }

    return result;
}

std::vector<QPointF> Dataset::get_coordinate_points(const std::vector<int>& frames) const
{
    std::vector<QPointF> result;
    result.reserve(samples_.size()*frames.size());

    for (const Sample& sample : samples_)
    {
        std::vector<QPointF> coordinates = sample.get_coordinates(frames);
        result.insert(result.end(), std::make_move_iterator(coordinates.begin()), std::make_move_iterator(coordinates.end()));
    }
    return result;
}



QPointF Dataset::get_coordinate_from_sample(QString id, int frame) const
{
    for (const Sample& sample : samples_)
    {
        if (sample.get_id() == id)
        {
            return sample.get_coordinate(frame);
        }
    }
    return QPointF();
}

std::vector<QPointF> Dataset::get_coordinates_from_sample(QString id, const std::vector<int>& frames) const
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

void Dataset::add_coordinate(QString id, int frame, QPointF coordinates)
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

void Dataset::add_coordinate(QString id, int frame, QPointF coordinates, bool manually_set)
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

void Dataset::add_coordinates(QString id, std::vector<int> frames, std::vector<QPointF> coordinates)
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

void Dataset::add_coordinates(QString id, std::vector<int> frames, std::vector<QPointF> coordinates, std::vector<bool> manually_set)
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

void Dataset::add_coordinate(QHash<QString, QPointF> coordinates, int frame)
{
    for (auto it = coordinates.constBegin(); it != coordinates.constEnd(); ++it)
    {
        add_coordinate(it.key(), frame, it.value());
    }
}

void Dataset::add_coordinate(QHash<QString, QPointF> coordinates, int frame, bool manually_set)
{
    for (auto it = coordinates.constBegin(); it != coordinates.constEnd(); ++it)
    {
        add_coordinate(it.key(), frame, it.value(), manually_set);
    }
}

void Dataset::add_coordinate(QHash<QString, std::vector<QPointF>> coordinates, std::vector<int> frames)
{
    for (auto it = coordinates.constBegin(); it != coordinates.constEnd(); ++it)
    {
        add_coordinates(it.key(), frames, it.value());
    }
}

void Dataset::add_coordinate(QHash<QString, std::vector<QPointF>> coordinates, std::vector<int> frames, std::vector<bool> manually_set)
{
    for (auto it = coordinates.constBegin(); it != coordinates.constEnd(); ++it)
    {
        add_coordinates(it.key(), frames, it.value(), manually_set);
    }
}

Sample* Dataset::get_sample(QString id)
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

void Dataset::add_sample(QString id)
{
    samples_.emplace_back(id);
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
        times_.resize(static_cast<std::size_t>(frame) + 1);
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

std::vector<QString> Dataset::get_sample_ids()
{
    std::vector<QString> sample_ids;
    sample_ids.reserve(samples_.size());
    for (const Sample& sample : samples_)
    {
        sample_ids.push_back(sample.get_id());
    }
    return sample_ids;
}

const std::vector<QString> Dataset::get_sample_ids() const
{
    std::vector<QString> sample_ids;
    sample_ids.reserve(samples_.size());
    for (const Sample& sample : samples_)
    {
        sample_ids.push_back(sample.get_id());
    }
    return sample_ids;
}


void Dataset::set_sample_ids(std::vector<QString> sample_ids)
{
    samples_.clear();
    samples_.reserve(sample_ids.size());
    for (const QString& id : sample_ids)
    {
        samples_.emplace_back(id);
    }
}