
#include <gtest/gtest.h>

#include "quappo/table/dataset.hpp"

#include <cmath>
#include <limits>
#include <map>
#include <vector>

class DatasetTest : public ::testing::Test {
  protected:
    Dataset dataset;

    const cv::Point2f point{10.0f, 20.0f};
    const cv::Point2f another_point{30.0f, 40.0f};

    void SetUp() override {
        dataset = Dataset("Dataset1", 5);
    }
};

// ============================================================
// Constructors
// ============================================================

TEST_F(DatasetTest, DefaultConstructor) {
    Dataset d;

    EXPECT_TRUE(d.empty());
    EXPECT_EQ(d.frame_count(), 0);
    EXPECT_EQ(d.sample_count(), 0);
}

TEST_F(DatasetTest, ConstructorWithId) {
    Dataset d("Test");

    EXPECT_EQ(d.id(), "Test");
    EXPECT_EQ(d.frame_count(), 0);
}

TEST_F(DatasetTest, ConstructorWithSize) {
    Dataset d(10);

    EXPECT_EQ(d.frame_count(), 10);
    EXPECT_EQ(d.sample_count(), 0);
}

TEST_F(DatasetTest, ConstructorWithIdAndSize) {
    Dataset d("Test", 10);

    EXPECT_EQ(d.id(), "Test");
    EXPECT_EQ(d.frame_count(), 10);
    EXPECT_EQ(d.sample_count(), 0);
}

// ============================================================
// Identification
// ============================================================

TEST_F(DatasetTest, SetId) {
    dataset.set_id("NewID");

    EXPECT_EQ(dataset.id(), "NewID");
}

// ============================================================
// Size
// ============================================================

TEST_F(DatasetTest, Resize) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.resize(10);

    EXPECT_EQ(dataset.frame_count(), 10);
    EXPECT_EQ(dataset.sample_count(), 2);

    EXPECT_EQ(dataset.sample("A")->size(), 10);
    EXPECT_EQ(dataset.sample("B")->size(), 10);
}

TEST_F(DatasetTest, ResizePreservesCoordinates) {
    dataset.add_sample("A");

    dataset.set_coordinate("A", 2, point);

    dataset.resize(10);

    EXPECT_EQ(dataset.coordinate("A", 2), point);
    EXPECT_EQ(dataset.sample("A")->size(), 10);
}

TEST_F(DatasetTest, ResizeSmaller) {
    dataset.add_sample("A");

    dataset.set_coordinate("A", 1, point);
    dataset.set_coordinate("A", 4, another_point);

    dataset.resize(3);

    EXPECT_EQ(dataset.frame_count(), 3);
    EXPECT_EQ(dataset.sample("A")->size(), 3);
    EXPECT_EQ(dataset.missing_count(), 2);
}

// ============================================================
// Samples
// ============================================================

TEST_F(DatasetTest, AddSample) {
    dataset.add_sample("A");

    ASSERT_EQ(dataset.sample_count(), 1);

    EXPECT_TRUE(dataset.contains_sample("A"));
    EXPECT_EQ(dataset.sample("A")->size(), dataset.frame_count());
}

TEST_F(DatasetTest, AddMultipleSamples) {
    dataset.add_sample("A");
    dataset.add_sample("B");
    dataset.add_sample("C");

    EXPECT_EQ(dataset.sample_count(), 3);
}

TEST_F(DatasetTest, InsertSample) {
    dataset.add_sample("A");
    dataset.add_sample("C");

    dataset.insert_sample("B", 1);

    ASSERT_EQ(dataset.sample_count(), 3);

    EXPECT_EQ(dataset.sample(0).id(), "A");
    EXPECT_EQ(dataset.sample(1).id(), "B");
    EXPECT_EQ(dataset.sample(2).id(), "C");
}

TEST_F(DatasetTest, RemoveSampleById) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.remove_sample("A");

    EXPECT_EQ(dataset.sample_count(), 1);
    EXPECT_FALSE(dataset.contains_sample("A"));
    EXPECT_TRUE(dataset.contains_sample("B"));
}

TEST_F(DatasetTest, RemoveSampleByIndex) {
    dataset.add_sample("A");
    dataset.add_sample("B");
    dataset.add_sample("C");

    dataset.remove_sample(1);

    ASSERT_EQ(dataset.sample_count(), 2);

    EXPECT_EQ(dataset.sample(0).id(), "A");
    EXPECT_EQ(dataset.sample(1).id(), "C");
}

TEST_F(DatasetTest, SampleIndex) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    EXPECT_EQ(dataset.sample_index("A"), 0);
    EXPECT_EQ(dataset.sample_index("B"), 1);
}

TEST_F(DatasetTest, SampleIndexNotFound) {
    EXPECT_EQ(dataset.sample_index("Unknown"), std::numeric_limits<std::size_t>::max());
}

TEST_F(DatasetTest, ContainsSample) {
    dataset.add_sample("A");

    EXPECT_TRUE(dataset.contains_sample("A"));
    EXPECT_FALSE(dataset.contains_sample("B"));
}

TEST_F(DatasetTest, SampleReturnsNullptrForUnknownId) {
    EXPECT_EQ(dataset.sample("Unknown"), nullptr);

    const Dataset &const_dataset = dataset;

    EXPECT_EQ(const_dataset.sample("Unknown"), nullptr);
}

TEST_F(DatasetTest, SampleIds) {
    dataset.add_sample("A");
    dataset.add_sample("B");
    dataset.add_sample("C");

    const auto ids = dataset.sample_ids();

    ASSERT_EQ(ids.size(), 3);

    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "B");
    EXPECT_EQ(ids[2], "C");
}

TEST_F(DatasetTest, NewSampleHasCorrectFrameCount) {
    dataset.add_sample("A");

    EXPECT_EQ(dataset.sample("A")->size(), dataset.frame_count());
}

TEST_F(DatasetTest, SampleAddedAfterResize) {
    dataset.resize(10);
    dataset.add_sample("A");

    EXPECT_EQ(dataset.sample("A")->size(), 10);
}

// ============================================================
// Coordinates
// ============================================================

TEST_F(DatasetTest, SetAndGetCoordinate) {
    dataset.add_sample("A");

    EXPECT_TRUE(dataset.set_coordinate("A", 2, point));

    EXPECT_EQ(dataset.coordinate("A", 2), point);
}

TEST_F(DatasetTest, SetCoordinateForMultipleSamples) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    std::map<std::string, cv::Point2f> coordinates{{"A", point}, {"B", another_point}};

    dataset.set_coordinate(coordinates, 1);

    EXPECT_EQ(dataset.coordinate("A", 1), point);
    EXPECT_EQ(dataset.coordinate("B", 1), another_point);
}

TEST_F(DatasetTest, GetCoordinatesForFrame) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 2, point);
    dataset.set_coordinate("B", 2, another_point);

    const auto result = dataset.coordinate(2);

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result.at("A"), point);
    EXPECT_EQ(result.at("B"), another_point);
}

TEST_F(DatasetTest, GetCoordinatesForMultipleFrames) {
    dataset.add_sample("A");

    dataset.set_coordinate("A", 0, point);
    dataset.set_coordinate("A", 2, another_point);

    const auto result = dataset.coordinates("A", {0, 2});

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result[0], point);
    EXPECT_EQ(result[1], another_point);
}

TEST_F(DatasetTest, CoordinatePoints) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 0, point);
    dataset.set_coordinate("B", 0, another_point);

    const auto result = dataset.coordinate_points({0});

    ASSERT_EQ(result.size(), 2);

    EXPECT_EQ(result[0], point);
    EXPECT_EQ(result[1], another_point);
}

// ============================================================
// Coordinate modification
// ============================================================

TEST_F(DatasetTest, SetMultipleCoordinates) {
    dataset.add_sample("A");

    dataset.set_coordinates("A", {0, 2, 4}, {point, another_point, point});

    EXPECT_EQ(dataset.coordinate("A", 0), point);
    EXPECT_EQ(dataset.coordinate("A", 2), another_point);
    EXPECT_EQ(dataset.coordinate("A", 4), point);
}

TEST_F(DatasetTest, SetMultipleCoordinatesForMultipleSamples) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    std::map<std::string, std::vector<cv::Point2f>> coordinates{{"A", {point, another_point}}, {"B", {another_point, point}}};

    dataset.set_coordinates(coordinates, {0, 1});

    EXPECT_EQ(dataset.coordinate("A", 0), point);
    EXPECT_EQ(dataset.coordinate("A", 1), another_point);

    EXPECT_EQ(dataset.coordinate("B", 0), another_point);
    EXPECT_EQ(dataset.coordinate("B", 1), point);
}

// ============================================================
// Coordinate removal
// ============================================================

TEST_F(DatasetTest, RemoveCoordinate) {
    dataset.add_sample("A");

    dataset.set_coordinate("A", 1, point);
    dataset.remove_coordinate("A", 1);

    EXPECT_TRUE(dataset.sample("A")->is_missing(1));
}

TEST_F(DatasetTest, RemoveCoordinatesForAllSamples) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 1, point);
    dataset.set_coordinate("B", 1, another_point);

    dataset.remove_coordinate(1);

    EXPECT_TRUE(dataset.sample("A")->is_missing(1));
    EXPECT_TRUE(dataset.sample("B")->is_missing(1));
}

TEST_F(DatasetTest, ClearCoordinates) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 0, point, true);
    dataset.set_coordinate("B", 2, another_point, true);

    dataset.clear_coordinates();

    EXPECT_EQ(dataset.frame_count(), 5);
    EXPECT_EQ(dataset.sample_count(), 2);
    EXPECT_EQ(dataset.missing_count(), 10);

    for (const Sample &current : dataset.samples()) {
        EXPECT_EQ(current.missing_count(), 5);

        for (int i = 0; i < 5; ++i) {
            EXPECT_TRUE(current.is_missing(i));
            EXPECT_FALSE(current.is_write_protected(i));
        }
    }
}

TEST_F(DatasetTest, ClearCoordinatesForOneSample) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 0, point);
    dataset.set_coordinate("B", 0, another_point);

    dataset.clear_coordinates("A");

    EXPECT_TRUE(dataset.sample("A")->is_missing(0));
    EXPECT_FALSE(dataset.sample("B")->is_missing(0));
}

// ============================================================
// Time management
// ============================================================

TEST_F(DatasetTest, SetAndGetTime) {
    dataset.set_time(2, 1.5);

    EXPECT_DOUBLE_EQ(dataset.time(2), 1.5);
}

TEST_F(DatasetTest, SetTimes) {
    const std::vector<double> times{0.0, 0.04, 0.08, 0.12};

    dataset.set_times(times);

    EXPECT_EQ(dataset.frame_count(), 4);
    EXPECT_EQ(dataset.times(), times);
}

TEST_F(DatasetTest, SetTimesPreservesSampleSizeInvariant) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_times({0.0, 0.1, 0.2});

    EXPECT_EQ(dataset.frame_count(), 3);

    EXPECT_EQ(dataset.sample("A")->size(), 3);
    EXPECT_EQ(dataset.sample("B")->size(), 3);
}

TEST_F(DatasetTest, SetTimePreservesSampleSizeInvariant) {
    dataset.add_sample("A");

    dataset.set_time(8, 0.8);

    EXPECT_EQ(dataset.frame_count(), 9);
    EXPECT_EQ(dataset.sample("A")->size(), 9);
}

// ============================================================
// Missing coordinates
// ============================================================

TEST_F(DatasetTest, MissingCountInitially) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    EXPECT_EQ(dataset.missing_count(), 10);
}

TEST_F(DatasetTest, MissingCountAfterSettingCoordinates) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 0, point);
    dataset.set_coordinate("A", 1, point);
    dataset.set_coordinate("B", 2, point);

    EXPECT_EQ(dataset.missing_count(), 7);
}

TEST_F(DatasetTest, MissingCountAfterRemovingCoordinate) {
    dataset.add_sample("A");

    dataset.set_coordinate("A", 0, point);
    dataset.remove_coordinate("A", 0);

    EXPECT_EQ(dataset.missing_count(), 5);
}

TEST_F(DatasetTest, MissingCountAfterRemovingSample) {
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_coordinate("A", 0, point);

    EXPECT_EQ(dataset.missing_count(), 9);

    dataset.remove_sample("A");

    EXPECT_EQ(dataset.missing_count(), 5);
}

TEST_F(DatasetTest, AddMultipleDuplicateSamples) {
    dataset.add_sample("A");
    dataset.add_sample("A");
    dataset.add_sample("A");

    ASSERT_EQ(dataset.sample_count(), 3);

    EXPECT_EQ(dataset.sample(0).id(), "A");
    EXPECT_EQ(dataset.sample(1).id(), "A (1)");
    EXPECT_EQ(dataset.sample(2).id(), "A (2)");
}