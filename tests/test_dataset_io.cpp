#include <cstdio>
#include <fstream>

#include <gtest/gtest.h>

#include <QTemporaryDir>
#include <QString>
#include <QDir>
#include <fstream>
#include <algorithm>

#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"

namespace {

std::string temporary_csv_path(const std::string& name)
{
    return std::tmpnam(nullptr) + std::string("-") + name;
}

std::string write_test_csv(
    QTemporaryDir& directory,
    const QString& filename,
    const std::string& content)
{
    const std::string path =
        directory.filePath(filename).toStdString();

    std::ofstream file(path);

    if (!file.is_open())
    {
        return {};
    }

    file << content;
    file.close();

    return path;
}

std::size_t count_csv_columns(const std::string& line)
{
    return static_cast<std::size_t>(
        std::count(line.begin(), line.end(), ',')
    ) + 1;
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


TEST(DatasetIOTest, ImportWindowsLineEndings)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "windows.csv",
        "frame,time,A_x,A_y\r\n"
        "0,0.5,10,20\r\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_FLOAT_EQ(
        dataset.get_coordinate_from_sample("A", 0).x, 10.0f
    );
}

TEST(DatasetIOTest, ImportInvalidCoordinateReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "invalid_coordinate.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,invalid,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;

    Dataset dataset;
    EXPECT_NO_THROW(dataset = io.import_csv(path));

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportInvalidTimeReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "invalid_time.csv",
        "frame,time,A_x,A_y\n"
        "0,invalid,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;

    Dataset dataset;
    EXPECT_NO_THROW(dataset = io.import_csv(path));

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportFrameOverflowDoesNotThrow)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "frame_overflow.csv",
        "frame,time,A_x,A_y\n"
        "999999999999999999999999,0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset;

    EXPECT_NO_THROW(dataset = io.import_csv(path));
    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportCoordinateOverflowDoesNotThrow)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "coordinate_overflow.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,1e1000,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset;

    EXPECT_NO_THROW(dataset = io.import_csv(path));
    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportNumericValuesWithTrailingCharactersIsRejected)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "trailing_characters.csv",
        "frame,time,A_x,A_y\n"
        "0abc,0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportInvalidCoordinateWithTrailingCharactersIsRejected)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "coordinate_trailing.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,10abc,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportMissingCoordinateComponentMakesWholePointMissing)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "missing_component.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));

    const cv::Point2f coordinate =
        dataset.get_coordinate_from_sample("A", 0);

    EXPECT_TRUE(std::isnan(coordinate.x));
    EXPECT_TRUE(std::isnan(coordinate.y));
}

TEST(DatasetIOTest, ImportRowWithTooManyColumnsReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "too_many_columns.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,10,20,30\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportEmptyCoordinateFields)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "empty_coordinates.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,,\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));

    EXPECT_TRUE(std::isnan(
        dataset.get_coordinate_from_sample("A", 0).x
    ));

    EXPECT_TRUE(std::isnan(
        dataset.get_coordinate_from_sample("A", 0).y
    ));
}



TEST(DatasetIOTest, ExportSamplesWithDifferentLengthsProducesConsistentRows)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;

    dataset.add_time(0, 0.0);
    dataset.add_time(1, 0.1);
    dataset.add_time(2, 0.2);

    dataset.add_coordinate("A", 0, cv::Point2f(10, 20));
    dataset.add_coordinate("A", 2, cv::Point2f(30, 40));

    dataset.add_coordinate("B", 0, cv::Point2f(50, 60));

    const std::string path =
        dir.filePath("different_lengths.csv").toStdString();

    DatasetIO io;
    ASSERT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string header;
    ASSERT_TRUE(static_cast<bool>(std::getline(file, header)));

    const std::size_t expected_columns =
        count_csv_columns(header);

    EXPECT_EQ(expected_columns, 6u);

    std::string line;

    while (std::getline(file, line))
    {
        EXPECT_EQ(
            count_csv_columns(line),
            expected_columns
        ) << "Malformed CSV row: " << line;
    }
}

TEST(DatasetIOTest, ExportToInvalidDirectoryReturnsFalse)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;
    DatasetIO io;

    const std::string path =
        dir.filePath("missing/subdirectory/export.csv")
            .toStdString();

    EXPECT_FALSE(io.export_csv(dataset, path));
}

TEST(DatasetIOTest, ExportEmptyDatasetProducesValidHeader)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;
    DatasetIO io;

    const std::string path =
        dir.filePath("empty.csv").toStdString();

    ASSERT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string header;
    ASSERT_TRUE(static_cast<bool>(std::getline(file, header)));

    EXPECT_EQ(header, "frame,time");

    std::string line;
    EXPECT_FALSE(static_cast<bool>(std::getline(file, line)));
}

TEST(DatasetIOTest, ExportAndImportPreservesMissingCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset original;

    original.add_time(0, 0.0);
    original.add_time(1, 0.1);

    original.add_coordinate("A", 0, cv::Point2f(10, 20));

    const std::string path =
        dir.filePath("missing_roundtrip.csv").toStdString();

    DatasetIO io;

    ASSERT_TRUE(io.export_csv(original, path));

    Dataset imported = io.import_csv(path);

    ASSERT_TRUE(imported.sample_id_exist("A"));

    const cv::Point2f missing =
        imported.get_coordinate_from_sample("A", 1);

    EXPECT_TRUE(std::isnan(missing.x));
    EXPECT_TRUE(std::isnan(missing.y));
}


TEST(DatasetIOTest, ImportEmptyFileReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "empty.csv", ""
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset;

    EXPECT_NO_THROW(dataset = io.import_csv(path));
    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportHeaderOnlyPreservesSampleDefinitions)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir,
        "header_only.csv",
        "frame,time,A_x,A_y\n"
    );

    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_EQ(dataset.get_samples().size(), 1u);
    EXPECT_EQ(dataset.get_samples()[0].get_id(), "A");
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportIncompleteHeaderReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "incomplete_header.csv",
        "frame,time,A_x\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportDuplicateSampleIdsReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "duplicate_ids.csv",
        "frame,time,A_x,A_y,A_x,A_y\n"
        "0,0.5,10,20,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportMalformedHeaderReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "malformed_header.csv",
        "frame,time,A_x,B_y\n"
        "0,0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportNegativeFrameIndexReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "negative_frame.csv",
        "frame,time,A_x,A_y\n"
        "-1,0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportDuplicateFrameIndicesAreRejected)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "duplicate_frames.csv",
        "frame,time,A_x,A_y\n"
        "0,0.0,10,20\n"
        "0,0.1,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportNegativeTimeReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "negative_time.csv",
        "frame,time,A_x,A_y\n"
        "0,-0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportInfiniteTimeReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "infinite_time.csv",
        "frame,time,A_x,A_y\n"
        "0,inf,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportNanTimeReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "nan_time.csv",
        "frame,time,A_x,A_y\n"
        "0,nan,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportNanCoordinatesPreservesNan)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "nan_coordinates.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,nan,nan\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));

    const auto coordinate =
        dataset.get_coordinate_from_sample("A", 0);

    EXPECT_TRUE(std::isnan(coordinate.x));
    EXPECT_TRUE(std::isnan(coordinate.y));
}

TEST(DatasetIOTest, ImportInfiniteCoordinatesReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "infinite_coordinates.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,inf,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetIOTest, ImportIncompleteCoordinatePairPreservesMissingPoint)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "incomplete_point.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));

    const auto coordinate =
        dataset.get_coordinate_from_sample("A", 0);

    EXPECT_TRUE(std::isnan(coordinate.x));
    EXPECT_TRUE(std::isnan(coordinate.y));
}

TEST(DatasetIOTest, ImportLargeValidCoordinateDoesNotOverflow)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "large_coordinate.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,1000000,2000000\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));

    const auto coordinate =
        dataset.get_coordinate_from_sample("A", 0);

    EXPECT_FLOAT_EQ(coordinate.x, 1000000.0f);
    EXPECT_FLOAT_EQ(coordinate.y, 2000000.0f);
}

TEST(DatasetIOTest, ExportToExistingDirectoryReturnsFalse)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;
    DatasetIO io;

    EXPECT_FALSE(
        io.export_csv(dataset, dir.path().toStdString())
    );
}

TEST(DatasetIOTest, ExportCreatesReadableFile)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;
    dataset.add_time(0, 0.0);

    const std::string path =
        dir.filePath("readable.csv").toStdString();

    DatasetIO io;

    ASSERT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string header;
    ASSERT_TRUE(static_cast<bool>(std::getline(file, header)));

    EXPECT_EQ(header, "frame,time");
}

TEST(DatasetIOTest, ExportPreservesAllTimeFramesWithoutCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset dataset;

    dataset.add_time(0, 0.0);
    dataset.add_time(1, 0.1);
    dataset.add_time(2, 0.2);

    const std::string path =
        dir.filePath("time_only.csv").toStdString();

    DatasetIO io;
    ASSERT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string line;
    int rows = 0;

    std::getline(file, line);

    while (std::getline(file, line))
    {
        ++rows;
    }

    EXPECT_EQ(rows, 3);
}
TEST(DatasetIOTest, ImportUnsortedFramesAreAccepted)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "unsorted_frames.csv",
        "frame,time,A_x,A_y\n"
        "2,0.2,30,40\n"
        "0,0.0,10,20\n"
        "1,0.1,20,30\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_EQ(dataset.get_times().size(), 3u);
}
TEST(DatasetIOTest, ImportDuplicateNonAdjacentFramesAreRejected)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "duplicate_non_adjacent.csv",
        "frame,time,A_x,A_y\n"
        "0,0.0,10,20\n"
        "1,0.1,20,30\n"
        "0,0.2,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}
TEST(DatasetIOTest, ImportZeroTimeIsAccepted)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "zero_time.csv",
        "frame,time,A_x,A_y\n"
        "0,0.0,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_DOUBLE_EQ(dataset.get_time(0), 0.0);
}

TEST(DatasetIOTest, ImportMissingFrameIsFilledWithNan)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "missing_frame.csv",
        "frame,time,A_x,A_y\n"
        "0,0.0,10,20\n"
        "2,0.2,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_EQ(dataset.get_times().size(), 3u);

    EXPECT_DOUBLE_EQ(dataset.get_time(0), 0.0);
    EXPECT_TRUE(std::isnan(dataset.get_time(1)));
    EXPECT_DOUBLE_EQ(dataset.get_time(2), 0.2);

    const auto missing =
        dataset.get_coordinate_from_sample("A", 1);

    EXPECT_TRUE(std::isnan(missing.x));
    EXPECT_TRUE(std::isnan(missing.y));
}

TEST(DatasetIOTest, ImportMultipleMissingFramesAreFilledWithNan)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "multiple_missing_frames.csv",
        "frame,time,A_x,A_y\n"
        "0,0.0,10,20\n"
        "5,0.5,50,60\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_EQ(dataset.get_times().size(), 6u);

    for (int frame = 1; frame < 5; ++frame)
    {
        EXPECT_TRUE(std::isnan(dataset.get_time(frame)));

        const auto coordinate =
            dataset.get_coordinate_from_sample("A", frame);

        EXPECT_TRUE(std::isnan(coordinate.x));
        EXPECT_TRUE(std::isnan(coordinate.y));
    }
}

TEST(DatasetIOTest, ImportMissingFramesAreFilledForAllSamples)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "missing_frames_multiple_samples.csv",
        "frame,time,A_x,A_y,B_x,B_y\n"
        "0,0.0,10,20,30,40\n"
        "2,0.2,50,60,70,80\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_TRUE(dataset.sample_id_exist("B"));

    ASSERT_EQ(dataset.get_times().size(), 3u);

    for (const std::string& sample_id : {"A", "B"})
    {
        const auto coordinate =
            dataset.get_coordinate_from_sample(sample_id, 1);

        EXPECT_TRUE(std::isnan(coordinate.x));
        EXPECT_TRUE(std::isnan(coordinate.y));
    }

    EXPECT_TRUE(std::isnan(dataset.get_time(1)));
}
TEST(DatasetIOTest, ImportSingleColumnHeaderDoesNotCrashAndReturnsEmpty)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());
    const std::string path = write_test_csv(
    dir, "single_column.csv",
    "frame\n"
    );
    ASSERT_FALSE(path.empty());
    DatasetIO io;
    Dataset dataset;
    EXPECT_NO_THROW(dataset = io.import_csv(path));
    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}


TEST(DatasetIOTest, ImportInvalidXWithEmptyYIsRejected)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "invalid_x_empty_y.csv",
"frame,time,A_x,A_y\n"
"0,0.5,invalid,\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
EXPECT_TRUE(dataset.get_samples().empty());
EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportUppercaseCoordinateSuffixesAreAccepted)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "uppercase_suffixes.csv",
"frame,time,A_X,A_Y\n"
"0,0.5,10,20\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
ASSERT_TRUE(dataset.sample_id_exist("A"));
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).x, 10.0f);
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).y, 20.0f);
}

TEST(DatasetIOTest, ImportEmptySampleIdIsRejected)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "empty_sample_id.csv",
"frame,time,_x,_y\n"
"0,0.5,10,20\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
EXPECT_TRUE(dataset.get_samples().empty());
EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportNegativeCoordinatesAreAccepted)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "negative_coordinates.csv",
"frame,time,A_x,A_y\n"
"0,0.5,-15.5,-42.25\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
ASSERT_TRUE(dataset.sample_id_exist("A"));
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).x, -15.5f);
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).y, -42.25f);
}

TEST(DatasetIOTest, ImportLeadingSpacesInNumericFieldsAreAccepted)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "leading_spaces.csv",
"frame,time,A_x,A_y\n"
" 0, 0.5, 10.5, 20.5\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
ASSERT_TRUE(dataset.sample_id_exist("A"));
EXPECT_DOUBLE_EQ(dataset.get_time(0), 0.5);
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).x, 10.5f);
EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).y, 20.5f);
}

TEST(DatasetIOTest, ImportEmptyXWithInvalidYIsRejected)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
const std::string path = write_test_csv(
dir, "empty_x_invalid_y.csv",
"frame,time,A_x,A_y\n"
"0,0.5,,invalid\n"
);
ASSERT_FALSE(path.empty());
DatasetIO io;
Dataset dataset = io.import_csv(path);
EXPECT_TRUE(dataset.get_samples().empty());
EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ExportAndImportWithoutSamplesPreservesTimes)
{
QTemporaryDir dir;
ASSERT_TRUE(dir.isValid());
Dataset original;
original.add_time(0, 0.0);
original.add_time(1, 0.5);
const std::string path =
dir.filePath("times_only_roundtrip.csv").toStdString();
DatasetIO io;
ASSERT_TRUE(io.export_csv(original, path));
Dataset imported = io.import_csv(path);
EXPECT_TRUE(imported.get_samples().empty());
ASSERT_EQ(imported.get_times().size(), 2u);
EXPECT_DOUBLE_EQ(imported.get_time(0), 0.0);
EXPECT_DOUBLE_EQ(imported.get_time(1), 0.5);
}

TEST(DatasetIOTest, ImportFinalRowWithoutTrailingNewline)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "no_trailing_newline.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,10,20"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_EQ(dataset.get_times().size(), 1u);
    EXPECT_DOUBLE_EQ(dataset.get_time(0), 0.5);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).x, 10.0f);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).y, 20.0f);
}

TEST(DatasetIOTest, ImportRowWithMissingColumnReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "missing_column.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,10,20\n"
        "1,0.6,30\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportInvalidYCoordinateReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "invalid_y.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,10,invalid\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportFractionalFrameIndexReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "fractional_frame.csv",
        "frame,time,A_x,A_y\n"
        "0.5,0.5,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportTimeWithTrailingCharactersReturnsEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "time_trailing_characters.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5seconds,10,20\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ExportOverwritesExistingFile)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "overwrite.csv",
        "old contents that must be replaced\n"
    );
    ASSERT_FALSE(path.empty());

    Dataset dataset;
    dataset.add_time(0, 0.25);

    DatasetIO io;
    ASSERT_TRUE(io.export_csv(dataset, path));

    std::ifstream file(path);
    ASSERT_TRUE(file.is_open());

    std::string header;
    std::string row;
    ASSERT_TRUE(static_cast<bool>(std::getline(file, header)));
    ASSERT_TRUE(static_cast<bool>(std::getline(file, row)));

    EXPECT_EQ(header, "frame,time");
    EXPECT_EQ(row, "0,0.25");
    EXPECT_FALSE(static_cast<bool>(std::getline(file, row)));
}

TEST(DatasetIOTest, ImportWhitespaceOnlyNumericFieldsReturnEmptyDataset)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "whitespace_numeric.csv",
        "frame,time,A_x,A_y\n"
        "   ,   ,   ,   \n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ImportCrLfWithoutFinalNewline)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "crlf_no_final_newline.csv",
        "frame,time,A_x,A_y\r\n"
        "0,0.5,10,20\r\n"
        "1,1.5,30,40"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_EQ(dataset.get_times().size(), 2u);
    EXPECT_DOUBLE_EQ(dataset.get_time(1), 1.5);
}

TEST(DatasetIOTest, ImportMixedCaseCoordinateSuffixesAreAccepted)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "mixed_case_suffixes.csv",
        "frame,time,A_X,A_y,B_x,B_Y\n"
        "0,0.5,10,20,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_TRUE(dataset.sample_id_exist("B"));
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).x, 10.0f);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 0).y, 20.0f);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("B", 0).x, 30.0f);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("B", 0).y, 40.0f);
}

TEST(DatasetIOTest, ImportMultipleSamplesWithMixedMissingCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "mixed_missing_samples.csv",
        "frame,time,A_x,A_y,B_x,B_y\n"
        "0,0.0,10,20,,\n"
        "1,0.1,,30,40,50\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_TRUE(dataset.sample_id_exist("B"));

    EXPECT_TRUE(std::isnan(dataset.get_coordinate_from_sample("A", 1).x));
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("A", 1).y, 30.0f);
    EXPECT_TRUE(std::isnan(dataset.get_coordinate_from_sample("B", 0).x));
    EXPECT_TRUE(std::isnan(dataset.get_coordinate_from_sample("B", 0).y));
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("B", 1).x, 40.0f);
    EXPECT_FLOAT_EQ(dataset.get_coordinate_from_sample("B", 1).y, 50.0f);
}

TEST(DatasetIOTest, ImportUnsortedFramesWithMissingIntermediateFrame)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "unsorted_missing_frame.csv",
        "frame,time,A_x,A_y\n"
        "3,0.3,40,50\n"
        "0,0.0,10,20\n"
        "2,0.2,30,40\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    ASSERT_EQ(dataset.get_times().size(), 4u);

    EXPECT_TRUE(std::isnan(dataset.get_time(1)));
    EXPECT_TRUE(std::isnan(dataset.get_coordinate_from_sample("A", 1).x));
    EXPECT_DOUBLE_EQ(dataset.get_time(2), 0.2);
    EXPECT_DOUBLE_EQ(dataset.get_time(3), 0.3);
}

TEST(DatasetIOTest, ExportAndImportNanAndInfiniteCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset original;
    original.add_time(0, 0.5);
    original.add_coordinate("A", 0, cv::Point2f(
        std::numeric_limits<float>::quiet_NaN(),
        std::numeric_limits<float>::infinity()));

    const std::string path =
        dir.filePath("nan_inf_export.csv").toStdString();

    DatasetIO io;
    ASSERT_TRUE(io.export_csv(original, path));

    Dataset imported = io.import_csv(path);
    EXPECT_TRUE(imported.get_samples().empty());
}

TEST(DatasetIOTest, ImportExtremelySmallAndLargeCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "numeric_range.csv",
        "frame,time,A_x,A_y\n"
        "0,0.5,1e-40,1e38\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    ASSERT_TRUE(dataset.sample_id_exist("A"));
    const cv::Point2f coordinate =
        dataset.get_coordinate_from_sample("A", 0);

    EXPECT_NEAR(coordinate.x, 1e-40f, 1e-45f);
    EXPECT_GT(coordinate.y, 1e37f);
}

TEST(DatasetIOTest, ImportBlankRowsAfterHeader)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "blank_rows.csv",
        "frame,time,A_x,A_y\n"
        "\n"
        "\n"
    );
    ASSERT_FALSE(path.empty());

    DatasetIO io;
    Dataset dataset = io.import_csv(path);

    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetIOTest, ExportToReadOnlyFileReturnsFalse)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const std::string path = write_test_csv(
        dir, "readonly.csv", "existing data\n"
    );
    ASSERT_FALSE(path.empty());

    QFile file(QString::fromStdString(path));
    ASSERT_TRUE(file.exists());
    ASSERT_TRUE(file.setPermissions(QFileDevice::ReadOwner));

    Dataset dataset;
    DatasetIO io;

    if (file.permissions().testFlag(QFileDevice::WriteOwner))
    {
        GTEST_SKIP() << "Current platform still permits writing read-only files";
    }

    EXPECT_FALSE(io.export_csv(dataset, path));
}
