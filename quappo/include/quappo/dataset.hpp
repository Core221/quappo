#pragma once

#include <vector>
#include <QString>

#include "quappo/coordinate.hpp"

class Dataset
{
public:
    Dataset();
    explicit Dataset(const QString& video_path);

    const std::vector<Coordinate>& coordinates() const;

    std::size_t size() const;
    const Coordinate& get_coordinate(std::size_t index) const;
    void add_coordinate(const Coordinate& coordinate);
    void set_coordinate(std::size_t index, const Coordinate& coordinate);
    void remove_coordinate(std::size_t index);
    void clear();

    void set_video_path(const QString& video_path);
    const QString& get_video_path() const;

    const std::vector<QString>& get_sample_ids() const;
    const QString get_sample_id(int index) const;
    void set_sample_ids(const std::vector<QString>& ids);
    void set_sample_id(const QString& id, const int& index);


private:
    QString video_path_;
    std::vector<QString> sample_ids_;
    std::vector<Coordinate> coordinates_;
};
