#pragma once

#include <vector>
#include <QHash>
#include <QString>
#include <QPointF>
#include <QFile>
#include <QTextStream>
#include <algorithm>

#include "sample.hpp"

class Dataset
{
public:
    Dataset();
    Dataset(const QString& id);
    Dataset(std::size_t size);
    Dataset(const QString& id, std::size_t size);

    void set_id(const QString& id);
    const QString& get_id() const;

    void set_size(std::size_t size);
    std::size_t size() const;

    QHash<QString, QPointF> get_coordinate(int frame) const;
    QHash<QString, std::vector<QPointF>> get_coordinates(const std::vector<int>& frames) const;
    std::vector<QPointF> get_coordinate_points(const std::vector<int>& frames) const;

    QPointF get_coordinate_from_sample(QString id,int frame) const;
    std::vector<QPointF> get_coordinates_from_sample(QString id, const std::vector<int>& frames) const;

    void add_coordinate(QString id, int frame, QPointF coordinates);
    void add_coordinate(QString id, int frame, QPointF coordinates, bool manually_set);
    void add_coordinates(QString id, std::vector<int> frames, std::vector<QPointF> coordinates);
    void add_coordinates(QString id, std::vector<int> frames, std::vector<QPointF> coordinates, std::vector<bool> manually_set);
    
    void add_coordinate(QHash<QString, QPointF>, int frame);
    void add_coordinate(QHash<QString, QPointF>, int frame, bool manually_set);
    void add_coordinate(QHash<QString, std::vector<QPointF>> coordinates, std::vector<int> frames);
    void add_coordinate(QHash<QString, std::vector<QPointF>> coordinates, std::vector<int> frames, std::vector<bool> manually_set);

    Sample* get_sample(QString id);
    const std::vector<Sample>& get_samples() const;
    std::vector<Sample>& get_samples();
    void add_sample(QString id);

    std::vector<QString> get_sample_ids();
    const std::vector<QString> get_sample_ids() const;
    void set_sample_ids(std::vector<QString> sample_ids);

    void add_time(int frame, double time);
    double get_time(int frame) const;

    const std::vector<double>& get_times() const;
    std::vector<double>& get_times();
    
private:
    std::vector<Sample> samples_;
    std::vector<double> times_;
    QString id_;
};
