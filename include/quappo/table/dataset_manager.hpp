#pragma once

#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"

class DatasetManager {

  public:
    DatasetManager();

  private:
    DatasetIO dataset_io_;
    std::vector<Dataset> datasets_;
};
