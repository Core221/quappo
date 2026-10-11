#pragma once

#include <vector>
#include <QString>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QStringList>
#include <algorithm>

#include "quappo/dataset.hpp"

class DatasetIO
{
public:
    DatasetIO();

    bool export_csv(const Dataset& dataset, const QString& file_path) const;
    Dataset import_csv(const QString& file_path);
private:

};
