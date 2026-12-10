#include <gtest/gtest.h>

#include "quappo/table/sample.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace
{

const cv::Point2f POINT_A(10.0f, 20.0f);
const cv::Point2f POINT_B(30.0f, 40.0f);
const cv::Point2f POINT_C(50.0f, 60.0f);
const float NAN_VALUE = std::numeric_limits<float>::quiet_NaN();
const cv::Point2f MISSING(NAN_VALUE, NAN_VALUE);

} // namespace

TEST(SampleEdgeCasesTest, LargeButBoundedFrameIndexGrowsAndFillsMissingFrames)
{
    Sample sample("A");
    constexpr int frame = 100000;

    sample.add_coordinate(frame, POINT_A);

    ASSERT_EQ(sample.size(), static_cast<std::size_t>(frame) + 1u);
    EXPECT_EQ(sample.get_coordinate(frame), POINT_A);
    EXPECT_EQ(sample.get_missing_coordinates(), static_cast<std::size_t>(frame));
}

TEST(SampleEdgeCasesTest, NegativeFrameDoesNotMutateSample)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A);

    EXPECT_THROW(sample.add_coordinate(-1, POINT_B), std::out_of_range);
    EXPECT_EQ(sample.size(), 2u);
    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, ResizingWithValidAndPartiallyMissingCoordinatesRecounts)
{
    Sample sample("A", 4);
    sample.add_coordinate(0, POINT_A);
    sample.add_coordinate(1, cv::Point2f(NAN_VALUE, 5.0f));
    sample.add_coordinate(2, POINT_B);

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);

    sample.set_size(6);
    EXPECT_EQ(sample.get_missing_coordinates(), 4u);
    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_TRUE(std::isnan(sample.get_coordinate(1).x));
    EXPECT_EQ(sample.get_coordinate(2), POINT_B);

    sample.set_size(3);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
    sample.set_size(5);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleEdgeCasesTest, ReaddingSameValidCoordinateDoesNotChangeMissingCount)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A);
    const auto missing_before = sample.get_missing_coordinates();

    sample.add_coordinate(0, POINT_A);

    EXPECT_EQ(sample.get_missing_coordinates(), missing_before);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, ReplacingNaNWithNaNDoesNotChangeMissingCount)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, MISSING);
    const auto missing_before = sample.get_missing_coordinates();

    sample.add_coordinate(0, cv::Point2f(NAN_VALUE, 5.0f));

    EXPECT_EQ(sample.get_missing_coordinates(), missing_before);
    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleEdgeCasesTest, ReplacingPartiallyMissingCoordinateWithAnotherPartialDoesNotChangeCount)
{
    Sample sample("A", 1);
    sample.add_coordinate(0, cv::Point2f(NAN_VALUE, 5.0f));

    sample.add_coordinate(0, cv::Point2f(5.0f, NAN_VALUE));

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
    EXPECT_TRUE(std::isnan(sample.get_coordinate(0).y));
}

TEST(SampleEdgeCasesTest, InfinityCombinedWithNanIsMissing)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, cv::Point2f(
        std::numeric_limits<float>::infinity(), NAN_VALUE));
    sample.add_coordinate(1, cv::Point2f(
        -std::numeric_limits<float>::infinity(), 3.0f));

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, ExtremeFiniteCoordinatesRemainValid)
{
    Sample sample("A", 2);
    const float largest = std::numeric_limits<float>::max();
    const float smallest_positive = std::numeric_limits<float>::denorm_min();

    sample.add_coordinate(0, cv::Point2f(largest, -largest));
    sample.add_coordinate(1, cv::Point2f(smallest_positive, -smallest_positive));

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
    EXPECT_FLOAT_EQ(sample.get_coordinate(0).x, largest);
    EXPECT_FLOAT_EQ(sample.get_coordinate(0).y, -largest);
    EXPECT_FLOAT_EQ(sample.get_coordinate(1).x, smallest_positive);
    EXPECT_FLOAT_EQ(sample.get_coordinate(1).y, -smallest_positive);
}

TEST(SampleEdgeCasesTest, CopyConstructorCopiesIdCoordinatesFlagsAndCounter)
{
    Sample original("copy-source", 3);
    original.add_coordinate(0, POINT_A, true);
    original.add_coordinate(1, MISSING, false);

    Sample copy(original);

    EXPECT_EQ(copy.get_id(), "copy-source");
    EXPECT_EQ(copy.size(), 3u);
    EXPECT_EQ(copy.get_coordinate(0), POINT_A);
    EXPECT_TRUE(std::isnan(copy.get_coordinate(1).x));
    EXPECT_TRUE(copy.get_manually_set(0));
    EXPECT_FALSE(copy.get_manually_set(1));
    EXPECT_EQ(copy.get_missing_coordinates(), 2u);

    copy.set_id("copy");
    copy.add_coordinate(0, POINT_B);
    EXPECT_EQ(original.get_id(), "copy-source");
    EXPECT_EQ(original.get_coordinate(0), POINT_A);
}

TEST(SampleEdgeCasesTest, CopyAssignmentCopiesStateAndIsIndependent)
{
    Sample original("source", 2);
    original.add_coordinate(0, POINT_A, true);
    Sample copy("other");

    copy = original;
    EXPECT_EQ(copy.get_id(), "source");
    EXPECT_EQ(copy.get_coordinate(0), POINT_A);
    EXPECT_TRUE(copy.get_manually_set(0));
    EXPECT_EQ(copy.get_missing_coordinates(), 1u);

    copy.add_coordinate(0, POINT_B);
    EXPECT_EQ(original.get_coordinate(0), POINT_A);
}

TEST(SampleEdgeCasesTest, MoveConstructorPreservesStateInDestination)
{
    Sample original("move-source", 2);
    original.add_coordinate(0, POINT_A, true);

    Sample moved(std::move(original));

    EXPECT_EQ(moved.get_id(), "move-source");
    EXPECT_EQ(moved.get_coordinate(0), POINT_A);
    EXPECT_TRUE(moved.get_manually_set(0));
    EXPECT_EQ(moved.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, MoveAssignmentPreservesStateInDestination)
{
    Sample original("move-source", 2);
    original.add_coordinate(1, POINT_B, true);
    Sample destination("destination", 1);

    destination = std::move(original);

    EXPECT_EQ(destination.get_id(), "move-source");
    EXPECT_EQ(destination.size(), 2u);
    EXPECT_EQ(destination.get_coordinate(1), POINT_B);
    EXPECT_TRUE(destination.get_manually_set(1));
    EXPECT_EQ(destination.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, EmptyAndUnicodeIdsArePreserved)
{
    Sample empty_id("");
    Sample unicode_id("測試 sample — объект");

    EXPECT_TRUE(empty_id.get_id().empty());
    EXPECT_EQ(unicode_id.get_id(), "測試 sample — объект");

    Sample copied(unicode_id);
    EXPECT_EQ(copied.get_id(), unicode_id.get_id());
}

TEST(SampleEdgeCasesTest, CoordinateRetrievalFromEmptySampleThrows)
{
    Sample sample("empty");

    EXPECT_THROW(sample.get_coordinate(0), std::out_of_range);
    EXPECT_THROW(sample.get_coordinate(-1), std::out_of_range);
}

TEST(SampleEdgeCasesTest, EmptyFrameSelectionsReturnEmptyVectors)
{
    Sample sample("A", 2);

    EXPECT_TRUE(sample.get_coordinates(std::vector<int>{}).empty());
    EXPECT_TRUE(sample.get_manually_set(std::vector<int>{}).empty());
}

TEST(SampleEdgeCasesTest, BulkManualFlagsWithRepeatedFramesUseLastValue)
{
    Sample sample("A", 2);

    sample.add_coordinates(
        {0, 0, 1},
        {POINT_A, POINT_B, POINT_C},
        {true, false, true}
    );

    EXPECT_EQ(sample.get_coordinate(0), POINT_B);
    EXPECT_EQ(sample.get_coordinate(1), POINT_C);
    EXPECT_FALSE(sample.get_manually_set(0));
    EXPECT_TRUE(sample.get_manually_set(1));
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleEdgeCasesTest, RepeatedFramesWithMissingAndValidValuesKeepCounterCorrect)
{
    Sample sample("A", 1);

    sample.add_coordinates(
        {0, 0, 0},
        {POINT_A, MISSING, POINT_B}
    );

    EXPECT_EQ(sample.get_coordinate(0), POINT_B);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleEdgeCasesTest, BulkNegativeFrameValidationPreventsPartialMutation)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A, true);

    EXPECT_THROW(
        sample.add_coordinates({0, -1}, {POINT_B, POINT_C}),
        std::out_of_range
    );

    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_EQ(sample.size(), 2u);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, BulkSizeMismatchDoesNotMutateCoordinates)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A);

    EXPECT_THROW(
        sample.add_coordinates({0, 1}, {POINT_B}),
        std::invalid_argument
    );

    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_EQ(sample.size(), 2u);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, ManualBulkSizeMismatchDoesNotMutateCoordinatesOrFlags)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A, true);

    EXPECT_THROW(
        sample.add_coordinates({0, 1}, {POINT_B, POINT_C}, {false}),
        std::invalid_argument
    );

    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, SetManualRejectsIntMaxWithoutChangingState)
{
    Sample sample("A", 1);

    EXPECT_THROW(
        sample.set_manually(std::numeric_limits<int>::max(), true),
        std::out_of_range
    );

    EXPECT_FALSE(sample.get_manually_set(0));
}

TEST(SampleEdgeCasesTest, SetSizeMaxThrowsWithoutChangingExistingSample)
{
    Sample sample("A", 2);
    sample.add_coordinate(0, POINT_A, true);

    EXPECT_THROW(
        sample.set_size(std::numeric_limits<std::size_t>::max()),
        std::length_error
    );

    EXPECT_EQ(sample.size(), 2u);
    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleEdgeCasesTest, ShrinkAndGrowPreservesRemainingFlagsAndRecountsMissing)
{
    Sample sample("A", 4);
    sample.add_coordinate(0, POINT_A, true);
    sample.add_coordinate(1, POINT_B, false);
    sample.add_coordinate(2, MISSING, true);
    sample.add_coordinate(3, POINT_C, true);

    sample.set_size(2);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));

    sample.set_size(5);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));
    EXPECT_FALSE(sample.get_manually_set(2));
    EXPECT_FALSE(sample.get_manually_set(4));
}

TEST(SampleEdgeCasesTest, RepeatedGrowthAndShrinkAcrossSeveralFramesKeepsStateConsistent)
{
    Sample sample("A", 6);
    sample.add_coordinate(1, POINT_A, true);
    sample.add_coordinate(4, POINT_B, true);
    sample.add_coordinate(5, cv::Point2f(NAN_VALUE, 4.0f));

    for (int iteration = 0; iteration < 10; ++iteration)
    {
        sample.set_size(10);
        EXPECT_EQ(sample.get_missing_coordinates(), 8u);
        EXPECT_TRUE(sample.get_manually_set(1));
        EXPECT_TRUE(sample.get_manually_set(4));
        EXPECT_FALSE(sample.get_manually_set(6));

        sample.set_size(5);
        EXPECT_EQ(sample.get_missing_coordinates(), 3u);
        EXPECT_TRUE(sample.get_manually_set(1));
        EXPECT_TRUE(sample.get_manually_set(4));
    }
}

TEST(SampleEdgeCasesTest, GettersDoNotChangeSampleState)
{
    Sample sample("A", 3);
    sample.add_coordinate(0, POINT_A, true);
    sample.add_coordinate(2, MISSING, false);
    const auto size_before = sample.size();
    const auto missing_before = sample.get_missing_coordinates();

    const auto all_coordinates = sample.get_coordinates();
    const auto selected_coordinates = sample.get_coordinates({0, 2});
    const auto selected_flags = sample.get_manually_set({0, 1, 2});
    const bool flag = sample.get_manually_set(0);

    EXPECT_EQ(all_coordinates.size(), 3u);
    EXPECT_EQ(selected_coordinates.size(), 2u);
    EXPECT_EQ(selected_flags.size(), 3u);
    EXPECT_TRUE(flag);
    EXPECT_EQ(sample.size(), size_before);
    EXPECT_EQ(sample.get_missing_coordinates(), missing_before);
    EXPECT_EQ(sample.get_coordinate(0), POINT_A);
}

TEST(SampleEdgeCasesTest, RepeatedCoordinateRetrievalReturnsSameReference)
{
    Sample sample("A", 1);
    sample.add_coordinate(0, POINT_A);

    const cv::Point2f& first = sample.get_coordinate(0);
    const cv::Point2f& second = sample.get_coordinate(0);

    EXPECT_EQ(&first, &second);
    EXPECT_EQ(first, POINT_A);
}

TEST(SampleEdgeCasesTest, LongSequenceOfOverwritesAndResizesKeepsCounterConsistent)
{
    Sample sample("A", 3);

    for (int iteration = 0; iteration < 50; ++iteration)
    {
        sample.add_coordinate(0, POINT_A);
        sample.add_coordinate(1, MISSING);
        sample.add_coordinate(2, cv::Point2f(NAN_VALUE, 1.0f));
        EXPECT_EQ(sample.get_missing_coordinates(), 2u);

        sample.add_coordinate(1, POINT_B);
        sample.add_coordinate(2, POINT_C);
        EXPECT_EQ(sample.get_missing_coordinates(), 0u);

        sample.add_coordinate(2, MISSING);
        EXPECT_EQ(sample.get_missing_coordinates(), 1u);

        sample.set_size(5);
        EXPECT_EQ(sample.get_missing_coordinates(), 3u);
        sample.set_size(3);
        EXPECT_EQ(sample.get_missing_coordinates(), 1u);
    }
}
