#pragma once

#include <QPointF>
#include <QString>

struct Coordinate
{
    QString video_id;
    QString sample_id;
    int frame;
    double time;
    QPointF point;
};