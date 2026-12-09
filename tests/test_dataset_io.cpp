#include <cstdio>
#include <fstream>

#include <gtest/gtest.h>

#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"

namespace {

std::string temporary_csv_path(const std::string& name)
{
    return std::tmpnam(nullptr) + std::string("-") + name;
}

} // namespace

TEST(DatasetIOTest, ExportReturnsTrueAndWritesHeader)
{
    Dataset dataset;
    dataset.add_time(0, 0.0);
    dataset.add_coordinate("A", 0, cv::Point2f(10.0f, 20.0f));

    const std::string path = temporary_csv_path("export.csv");
    DatasetIO io;

    EXPECT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string header;
    std::getline(file, header);
    EXPECT_EQ(header, "frame,time,A_x,A_y");

    file.close();
    std::remove(path.c_str());
}

TEST(DatasetIOTest, ExportAndImportRoundTrip)
{
    Dataset original;
    original.add_time(0, 0.5);
    original.add_time(1, 1.5);
    original.add_coordinate("A", 0, cv::Point2f(10.0f, 20.0f));
    original.add_coordinate("A", 1, cv::Point2f(30.0f, 40.0f));

    const std::string path = temporary_csv_path("roundtrip.csv");
    DatasetIO io;

    ASSERT_TRUE(io.export_csv(original, path));

    Dataset imported = io.import_csv(path);
    EXPECT_TRUE(imported.sample_id_exist("A"));
    EXPECT_DOUBLE_EQ(imported.get_time(0), 0.5);

    const cv::Point2f first = imported.get_coordinate_from_sample("A", 0);
    EXPECT_FLOAT_EQ(first.x, 10.0f);
    EXPECT_FLOAT_EQ(first.y, 20.0f);

    const cv::Point2f second = imported.get_coordinate_from_sample("A", 1);
    EXPECT_FLOAT_EQ(second.x, 30.0f);
    EXPECT_FLOAT_EQ(second.y, 40.0f);

    std::remove(path.c_str());
}

TEST(DatasetIOTest, ImportMissingFileReturnsEmptyDataset)
{
    DatasetIO io;
    Dataset dataset = io.import_csv("/definitely/missing/quappo.csv");

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_EQ(dataset.get_times().size(), 0u);
}

TEST(DatasetIOTest, ImportInvalidHeaderReturnsEmptyDataset)
{
    const std::string path = temporary_csv_path("invalid-header.csv");
    {
        std::ofstream file(path);
        file << "wrong,time,A_x,A_y\n";
    }

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    std::remove(path.c_str());
}

TEST(DatasetIOTest, ImportUnevenSampleColumnsReturnsEmptyDataset)
{
    const std::string path = temporary_csv_path("uneven.csv");
    {
        std::ofstream file(path);
        file << "frame,time,A_x\n";
        file << "0,0.0,1\n";
    }

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    std::remove(path.c_str());
}
