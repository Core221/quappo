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

    void add_coordinate(int frame, const QPointF& coordinate);
    void add_coordinates(const std::vector<int>& frames, const std::vector<QPointF>& coordinates);

    const QPointF& get_coordinate(int frame) const;
    std::vector<QPointF> get_coordinates(const std::vector<int>& frames) const;

    void set_id(const QString& id);
    const QString& get_id() const;

    void set_size(std::size_t size);
    std::size_t size() const;

private:
    QString id_;
    std::vector<QPointF> coordinates_;
};
