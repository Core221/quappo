
#include <gtest/gtest.h>

#include "quappo/table/sample.hpp"

#include <cmath>
#include <limits>
#include <vector>

class SampleTest : public ::testing::Test {
  protected:
    Sample sample;

    const cv::Point2f point{10.0f, 20.0f};
    const cv::Point2f another_point{30.0f, 40.0f};

    bool is_nan(const cv::Point2f &p) {
        return std::isnan(p.x) || std::isnan(p.y);
    }
};

// ============================================================
// Constructors
// ============================================================

TEST_F(SampleTest, DefaultConstructor) {
    EXPECT_TRUE(sample.empty());
    EXPECT_EQ(sample.size(), 0);
    EXPECT_EQ(sample.missing_count(), 0);
    EXPECT_TRUE(sample.id().empty());
}

TEST_F(SampleTest, ConstructorWithId) {
    Sample s("Sample1");

    EXPECT_EQ(s.id(), "Sample1");
    EXPECT_EQ(s.size(), 0);
}

TEST_F(SampleTest, ConstructorWithIdAndSize) {
    Sample s("Sample1", 5);

    EXPECT_EQ(s.id(), "Sample1");
    EXPECT_EQ(s.size(), 5);
    EXPECT_EQ(s.missing_count(), 5);

    for (int i = 0; i < 5; ++i) {
        EXPECT_TRUE(s.is_missing(i));
    }
}

// ============================================================
// Identification
// ============================================================

TEST_F(SampleTest, SetId) {
    sample.set_id("NewID");

    EXPECT_EQ(sample.id(), "NewID");
}

// ============================================================
// Size
// ============================================================

TEST_F(SampleTest, Resize) {
    sample.resize(5);

    EXPECT_EQ(sample.size(), 5);
    EXPECT_EQ(sample.missing_count(), 5);
}

TEST_F(SampleTest, ResizePreservesCoordinates) {
    sample.resize(3);
    sample.set_coordinate(1, point);

    sample.resize(5);

    EXPECT_EQ(sample.size(), 5);
    EXPECT_EQ(sample.coordinate(1), point);
    EXPECT_EQ(sample.missing_count(), 4);
}

TEST_F(SampleTest, ResizeSmaller) {
    sample.resize(5);

    sample.set_coordinate(1, point);
    sample.set_coordinate(3, another_point);

    sample.resize(2);

    EXPECT_EQ(sample.size(), 2);
    EXPECT_EQ(sample.missing_count(), 1);
}

TEST_F(SampleTest, Clear) {
    sample.resize(5);
    sample.set_coordinate(1, point);

    sample.clear();

    EXPECT_TRUE(sample.empty());
    EXPECT_EQ(sample.size(), 0);
    EXPECT_EQ(sample.missing_count(), 0);
}

// ============================================================
// Coordinate access
// ============================================================

TEST_F(SampleTest, CoordinateInitiallyMissing) {
    sample.resize(3);

    EXPECT_TRUE(sample.is_missing(0));
    EXPECT_TRUE(sample.is_missing(1));
    EXPECT_TRUE(sample.is_missing(2));
}

TEST_F(SampleTest, SetAndGetCoordinate) {
    sample.resize(3);

    EXPECT_TRUE(sample.set_coordinate(1, point));

    EXPECT_EQ(sample.coordinate(1), point);
    EXPECT_EQ(sample.missing_count(), 2);
}

TEST_F(SampleTest, CoordinateOutOfRange) {
    sample.resize(2);

    EXPECT_THROW(sample.coordinate(2), std::out_of_range);
    EXPECT_THROW(sample.data(2), std::out_of_range);
    EXPECT_THROW(sample.is_missing(2), std::out_of_range);
}

TEST_F(SampleTest, NegativeFrameThrows) {
    sample.resize(2);

    EXPECT_THROW(sample.coordinate(-1), std::out_of_range);
    EXPECT_THROW(sample.data(-1), std::out_of_range);
    EXPECT_THROW(sample.is_missing(-1), std::out_of_range);
}

// ============================================================
// Missing coordinates
// ============================================================

TEST_F(SampleTest, MissingCountAfterSettingCoordinate) {
    sample.resize(5);

    sample.set_coordinate(0, point);
    sample.set_coordinate(2, point);

    EXPECT_EQ(sample.missing_count(), 3);
}

TEST_F(SampleTest, MissingCountAfterRemovingCoordinate) {
    sample.resize(3);

    sample.set_coordinate(1, point);

    sample.remove_coordinate(1);

    EXPECT_EQ(sample.missing_count(), 3);
    EXPECT_TRUE(sample.is_missing(1));
}

TEST_F(SampleTest, MissingCountWithNaNCoordinate) {
    sample.resize(3);

    const float nan = std::numeric_limits<float>::quiet_NaN();

    sample.set_coordinate(0, cv::Point2f(nan, 10.0f));
    sample.set_coordinate(1, cv::Point2f(10.0f, nan));

    EXPECT_EQ(sample.missing_count(), 3);
}

TEST_F(SampleTest, MissingCountAfterOverwritingCoordinate) {
    sample.resize(2);

    sample.set_coordinate(0, point);
    sample.set_coordinate(0, another_point);

    EXPECT_EQ(sample.missing_count(), 1);
}

// ============================================================
// Write protection
// ============================================================

TEST_F(SampleTest, SetWriteProtected) {
    sample.resize(3);

    sample.set_write_protected(1, true);

    EXPECT_TRUE(sample.is_write_protected(1));
    EXPECT_FALSE(sample.is_write_protected(0));
}

TEST_F(SampleTest, ProtectedCoordinateCannotBeOverwritten) {
    sample.resize(3);

    sample.set_coordinate(1, point, true);

    EXPECT_FALSE(sample.set_coordinate(1, another_point));

    EXPECT_EQ(sample.coordinate(1), point);
}

TEST_F(SampleTest, UnprotectedCoordinateCanBeOverwritten) {
    sample.resize(3);

    sample.set_coordinate(1, point);
    EXPECT_TRUE(sample.set_coordinate(1, another_point));

    EXPECT_EQ(sample.coordinate(1), another_point);
}

TEST_F(SampleTest, RemoveCoordinateResetsWriteProtection) {
    sample.resize(3);

    sample.set_coordinate(1, point, true);
    sample.remove_coordinate(1);

    EXPECT_FALSE(sample.is_write_protected(1));
    EXPECT_TRUE(sample.is_missing(1));
}

TEST_F(SampleTest, UnlockCoordinate) {
    sample.resize(2);

    sample.set_coordinate(0, point, true);
    sample.set_write_protected(0, false);

    EXPECT_FALSE(sample.is_write_protected(0));
    EXPECT_TRUE(sample.set_coordinate(0, another_point));
}

// ============================================================
// Multiple coordinates
// ============================================================

TEST_F(SampleTest, SetMultipleCoordinates) {
    sample.resize(5);

    const std::vector<int> frames{0, 2, 4};
    const std::vector<cv::Point2f> points{point, another_point, point};

    sample.set_coordinates(frames, points);

    EXPECT_EQ(sample.coordinate(0), point);
    EXPECT_EQ(sample.coordinate(2), another_point);
    EXPECT_EQ(sample.coordinate(4), point);

    EXPECT_EQ(sample.missing_count(), 2);
}

TEST_F(SampleTest, SetMultipleCoordinatesWithWriteProtection) {
    sample.resize(3);

    const std::vector<int> frames{0, 1, 2};
    const std::vector<cv::Point2f> points{point, another_point, point};

    const std::vector<bool> protection{true, false, true};

    sample.set_coordinates(frames, points, protection);

    EXPECT_TRUE(sample.is_write_protected(0));
    EXPECT_FALSE(sample.is_write_protected(1));
    EXPECT_TRUE(sample.is_write_protected(2));
}

TEST_F(SampleTest, SetMultipleCoordinatesWithDifferentSizesThrows) {
    const std::vector<int> frames{0, 1};
    const std::vector<cv::Point2f> points{point};

    EXPECT_THROW(sample.set_coordinates(frames, points), std::invalid_argument);
}

TEST_F(SampleTest, RemoveMultipleCoordinates) {
    sample.resize(5);

    sample.set_coordinate(0, point);
    sample.set_coordinate(2, point);
    sample.set_coordinate(4, point);

    sample.remove_coordinates({0, 2});

    EXPECT_TRUE(sample.is_missing(0));
    EXPECT_TRUE(sample.is_missing(2));
    EXPECT_FALSE(sample.is_missing(4));

    EXPECT_EQ(sample.missing_count(), 4);
}

// ============================================================
// Clear coordinates
// ============================================================

TEST_F(SampleTest, ClearCoordinates) {
    sample.resize(5);

    sample.set_coordinate(0, point, true);
    sample.set_coordinate(1, another_point, true);
    sample.set_coordinate(3, point);

    sample.clear_coordinates();

    EXPECT_EQ(sample.size(), 5);
    EXPECT_EQ(sample.missing_count(), 5);

    for (int i = 0; i < 5; ++i) {
        EXPECT_TRUE(sample.is_missing(i));
        EXPECT_FALSE(sample.is_write_protected(i));
    }
}

// ============================================================
// Read-only data access
// ============================================================

TEST_F(SampleTest, DataContainsPositionAndWriteProtection) {
    sample.resize(2);
    sample.set_coordinate(0, point, true);

    const Coordinate &coordinate = sample.data(0);

    EXPECT_EQ(coordinate.position, point);
    EXPECT_TRUE(coordinate.write_protected);
}

TEST_F(SampleTest, CoordinatesReturnsCorrectValues) {
    sample.resize(3);

    sample.set_coordinate(0, point);
    sample.set_coordinate(2, another_point);

    const auto result = sample.coordinates();

    ASSERT_EQ(result.size(), 3);

    EXPECT_EQ(result[0], point);
    EXPECT_TRUE(is_nan(result[1]));
    EXPECT_EQ(result[2], another_point);
}
