#pragma once

#include <iostream>
#include <fstream>

#include <vector>
#include <string>
#include <string_view>
#include <algorithm>

#include <QFile>
#include <QFileInfo>
#include <QTextStream>

#include "quappo/table/dataset.hpp"

class DatasetIO
{
public:
    DatasetIO();

    bool export_csv(const Dataset& dataset, const std::string& file_path) const;
    Dataset import_csv(const std::string& file_path);
private:
    std::vector<std::string> split(const std::string& str, char delimiter);

};
