#pragma once

#include <vector>
#include <QString>
#include <QPointF>

class Sample
{
public:
    Sample();
    Sample(const QString& id);
    Sample(const QString& id, std::size_t size);

    void add_coordinate(int frame, const QPointF& coordinate, bool manually_set=false);
    void add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates);
    void add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates, const std::vector<bool>& manually_set);

    const QPointF& get_coordinate(int frame) const;
    std::vector<QPointF> get_coordinates(const std::vector<int>& frames) const;

    void set_manually(int frame, bool state);
    bool get_manually_set(int frame) const;
    std::vector<bool> get_manually_set(const std::vector<int>& frames) const;

    void set_id(const QString& id);
    const QString& get_id() const;

    void set_size(std::size_t size);
    std::size_t size() const;

        


private:
    QString id_;
    std::vector<QPointF> coordinates_;
    std::vector<bool> manually_set_;
};
