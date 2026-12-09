
#include <gtest/gtest.h>

#include "quappo/table/sample.hpp"

#include <limits>
#include <stdexcept>
#include <vector>

namespace
{

const cv::Point2f A(10.0f, 20.0f);
const cv::Point2f B(30.0f, 40.0f);
const cv::Point2f C(50.0f, 60.0f);

const float NAN_VALUE = std::numeric_limits<float>::quiet_NaN();

const cv::Point2f MISSING(NAN_VALUE, NAN_VALUE);

} // namespace


// ==================================================
// Construction
// ==================================================

TEST(SampleTest, DefaultConstruction)
{
    Sample sample;

    EXPECT_TRUE(sample.get_id().empty());
    EXPECT_EQ(sample.size(), 0u);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, ConstructWithId)
{
    Sample sample("object-1");

    EXPECT_EQ(sample.get_id(), "object-1");
    EXPECT_EQ(sample.size(), 0u);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, ConstructWithIdAndSize)
{
    Sample sample("object-1", 5);

    EXPECT_EQ(sample.get_id(), "object-1");
    EXPECT_EQ(sample.size(), 5u);
    EXPECT_EQ(sample.get_missing_coordinates(), 5u);
}


// ==================================================
// ID management
// ==================================================

TEST(SampleTest, SetAndGetId)
{
    Sample sample;

    sample.set_id("object-1");

    EXPECT_EQ(sample.get_id(), "object-1");
}

TEST(SampleTest, ChangeIdPreservesCoordinates)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);
    sample.set_id("B");

    EXPECT_EQ(sample.get_id(), "B");
    EXPECT_EQ(sample.get_coordinate(0), A);
}


// ==================================================
// Coordinate management
// ==================================================

TEST(SampleTest, AddAndRetrieveCoordinate)
{
    Sample sample("A");

    sample.add_coordinate(2, A);

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_coordinate(2), A);
}

TEST(SampleTest, AddCoordinateAtExistingFrameOverwritesValue)
{
    Sample sample("A", 3);

    sample.add_coordinate(1, A);
    sample.add_coordinate(1, B);

    EXPECT_EQ(sample.get_coordinate(1), B);
}

TEST(SampleTest, AddCoordinateDoesNotChangeOtherFrames)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(2, C);

    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(2), C);
}

TEST(SampleTest, GetAllCoordinates)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);
    sample.add_coordinate(2, C);

    const auto coordinates = sample.get_coordinates();

    ASSERT_EQ(coordinates.size(), 3u);

    EXPECT_EQ(coordinates[0], A);
    EXPECT_EQ(coordinates[1], B);
    EXPECT_EQ(coordinates[2], C);
}

TEST(SampleTest, GetCoordinatesForSelectedFrames)
{
    Sample sample("A", 4);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);
    sample.add_coordinate(2, C);

    const auto coordinates = sample.get_coordinates({0, 2});

    ASSERT_EQ(coordinates.size(), 2u);

    EXPECT_EQ(coordinates[0], A);
    EXPECT_EQ(coordinates[1], C);
}

TEST(SampleTest, GetCoordinatesForEmptyFrameList)
{
    Sample sample("A", 3);

    EXPECT_TRUE(sample.get_coordinates({}).empty());
}

TEST(SampleTest, GetCoordinateForInvalidFrameThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(sample.get_coordinate(5), std::out_of_range);
}

TEST(SampleTest, GetCoordinateForNegativeFrameThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(sample.get_coordinate(-1), std::out_of_range);
}

TEST(SampleTest, AddingCoordinateAtNegativeFrameThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(sample.add_coordinate(-1, A), std::out_of_range);
    EXPECT_EQ(sample.size(), 2u);
}


// ==================================================
// Multiple coordinate management
// ==================================================

TEST(SampleTest, AddMultipleCoordinates)
{
    Sample sample("A");

    sample.add_coordinates(
        {0, 1, 2},
        {A, B, C}
    );

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(1), B);
    EXPECT_EQ(sample.get_coordinate(2), C);
}

TEST(SampleTest, AddMultipleCoordinatesAtNonSequentialFrames)
{
    Sample sample("A");

    sample.add_coordinates(
        {0, 3},
        {A, B}
    );

    EXPECT_EQ(sample.size(), 4u);
    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(3), B);
}

TEST(SampleTest, AddMultipleCoordinatesWithManualFlags)
{
    Sample sample("A");

    sample.add_coordinates(
        {0, 1, 2},
        {A, B, C},
        {true, false, true}
    );

    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));
    EXPECT_TRUE(sample.get_manually_set(2));
}

TEST(SampleTest, AddingCoordinatesUpdatesMissingCount)
{
    Sample sample("A", 4);

    sample.add_coordinates(
        {0, 1, 2},
        {A, B, C}
    );

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}


// ==================================================
// Manual coordinate flags
// ==================================================

TEST(SampleTest, AddCoordinateWithManualFlag)
{
    Sample sample("A");

    sample.add_coordinate(1, A, true);

    EXPECT_TRUE(sample.get_manually_set(1));
}

TEST(SampleTest, ManualFlagCanBeChanged)
{
    Sample sample("A", 1);

    sample.add_coordinate(0, A, true);
    sample.set_manually(0, false);

    EXPECT_FALSE(sample.get_manually_set(0));
}

TEST(SampleTest, ManualFlagCanBeEnabled)
{
    Sample sample("A", 1);

    sample.add_coordinate(0, A, false);
    sample.set_manually(0, true);

    EXPECT_TRUE(sample.get_manually_set(0));
}

TEST(SampleTest, ManualFlagIsFalseForInvalidFrame)
{
    Sample sample("A", 2);

    EXPECT_FALSE(sample.get_manually_set(-1));
    EXPECT_FALSE(sample.get_manually_set(10));
}

TEST(SampleTest, GetManualFlagsForSelectedFrames)
{
    Sample sample("A");

    sample.add_coordinate(0, A, true);
    sample.add_coordinate(1, B, false);
    sample.add_coordinate(2, C, true);

    const auto result = sample.get_manually_set({0, 1, 2});

    ASSERT_EQ(result.size(), 3u);

    EXPECT_TRUE(result[0]);
    EXPECT_FALSE(result[1]);
    EXPECT_TRUE(result[2]);
}

TEST(SampleTest, SetManualFlagForInvalidFrameThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(sample.set_manually(-1, true), std::out_of_range);
    EXPECT_THROW(sample.set_manually(2, true), std::out_of_range);
}


// ==================================================
// Missing coordinates
// ==================================================

TEST(SampleTest, InitiallyAllCoordinatesAreMissing)
{
    Sample sample("A", 5);

    EXPECT_EQ(sample.get_missing_coordinates(), 5u);
}

TEST(SampleTest, AddingValidCoordinateReducesMissingCount)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, AddingAllValidCoordinatesRemovesMissingCount)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);
    sample.add_coordinate(2, C);

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, AddingNaNCoordinateIncreasesMissingCount)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, MISSING);

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleTest, ReplacingNaNCoordinateWithValidCoordinateReducesMissingCount)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, MISSING);

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);

    sample.add_coordinate(0, A);

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleTest, ReplacingValidCoordinateWithNaNIncreasesMissingCount)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);

    sample.add_coordinate(0, MISSING);

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, ReplacingValidCoordinateWithAnotherValidCoordinateDoesNotChangeMissingCount)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);
    sample.add_coordinate(0, B);

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleTest, CoordinateWithOnlyOneNaNComponentIsMissing)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, cv::Point2f(NAN_VALUE, 20.0f));

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, ValidCoordinateWithZeroValuesIsNotMissing)
{
    Sample sample("A", 1);

    sample.add_coordinate(0, cv::Point2f(0.0f, 0.0f));

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}


// ==================================================
// Size management
// ==================================================

TEST(SampleTest, SetSizeCreatesMissingCoordinates)
{
    Sample sample;

    sample.set_size(5);

    EXPECT_EQ(sample.size(), 5u);
    EXPECT_EQ(sample.get_missing_coordinates(), 5u);
}

TEST(SampleTest, SetSizeCanShrink)
{
    Sample sample("A", 10);

    sample.set_size(3);

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleTest, SetSizeCanBeZero)
{
    Sample sample("A", 5);

    sample.set_size(0);

    EXPECT_EQ(sample.size(), 0u);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, SetSizePreservesExistingCoordinates)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);

    sample.set_size(5);

    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(1), B);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleTest, SetSizeRepeatedlyDoesNotOvercountMissingCoordinates)
{
    Sample sample("A", 5);

    EXPECT_EQ(sample.get_missing_coordinates(), 5u);

    sample.set_size(10);
    EXPECT_EQ(sample.get_missing_coordinates(), 10u);

    sample.set_size(15);
    EXPECT_EQ(sample.get_missing_coordinates(), 15u);

    sample.set_size(3);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleTest, SetSizeRecalculatesMissingCoordinatesAfterValidEntries)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);

    sample.set_size(5);

    EXPECT_EQ(sample.get_missing_coordinates(), 3u);

    sample.set_size(2);

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, SetSizePreservesExistingCoordinatesAndMissingCount)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);

    sample.set_size(5);

    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(1), B);
}

TEST(SampleTest, GrowingAutomaticallyCreatesMissingFrames)
{
    Sample sample("A", 2);

    sample.add_coordinate(4, A);

    EXPECT_EQ(sample.size(), 5u);
    EXPECT_EQ(sample.get_missing_coordinates(), 4u);
}

TEST(SampleTest, GrowingAutomaticallyPreservesExistingCoordinates)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);
    sample.add_coordinate(4, B);

    EXPECT_EQ(sample.get_coordinate(0), A);
    EXPECT_EQ(sample.get_coordinate(4), B);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

 // ==================================================
 // Manual flag vector edge cases
 // ==================================================

TEST(SampleTest, ManualFlagsForEmptyFrameListAreEmpty)
{
    Sample sample("A", 3);

    const auto result =
        sample.get_manually_set(std::vector<int>{});

    EXPECT_TRUE(result.empty());
}

TEST(SampleTest, ManualFlagsForNegativeFrameThrow)
{
    Sample sample("A", 3);

    EXPECT_THROW(
        sample.get_manually_set(std::vector<int>{-1}),
        std::out_of_range
    );
}

TEST(SampleTest, ManualFlagsForOutOfRangeFrameThrow)
{
    Sample sample("A", 3);

    EXPECT_THROW(
        sample.get_manually_set(std::vector<int>{0, 3}),
        std::out_of_range
    );
}

TEST(SampleTest, ManualFlagsForDuplicateFramesReturnDuplicateValues)
{
    Sample sample("A", 2);

    sample.set_manually(0, true);

    const auto result =
        sample.get_manually_set(std::vector<int>{0, 0, 1});

    ASSERT_EQ(result.size(), 3u);

    EXPECT_TRUE(result[0]);
    EXPECT_TRUE(result[1]);
    EXPECT_FALSE(result[2]);
}

// ==================================================
// Bulk coordinate edge cases
// ==================================================

TEST(SampleTest, AddCoordinatesWithRepeatedFramesUsesLastValue)
{
    Sample sample("A", 2);

    sample.add_coordinates(
        {0, 0, 0},
        {A, B, C}
    );

    EXPECT_EQ(sample.get_coordinate(0), C);
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

TEST(SampleTest, AddCoordinatesWithRepeatedFramesKeepsMissingCountCorrect)
{
    Sample sample("A", 1);

    sample.add_coordinates(
        {0, 0, 0},
        {A, MISSING, B}
    );

    EXPECT_EQ(sample.get_coordinate(0), B);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, AddCoordinatesWithEmptyInputDoesNothing)
{
    Sample sample("A", 3);

    sample.add_coordinates(
        std::vector<int>{},
        std::vector<cv::Point2f>{}
    );

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleTest, AddCoordinatesWithEmptyManualFlagsDoesNothing)
{
    Sample sample("A", 3);

    sample.add_coordinates(
        std::vector<int>{},
        std::vector<cv::Point2f>{},
        std::vector<bool>{}
    );

    EXPECT_EQ(sample.size(), 3u);
}

// ==================================================
// Coordinate retrieval edge cases
// ==================================================

TEST(SampleTest, GetCoordinatesWithDuplicateFrames)
{
    Sample sample("A", 2);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);

    const auto result =
        sample.get_coordinates({0, 0, 1});

    ASSERT_EQ(result.size(), 3u);

    EXPECT_EQ(result[0], A);
    EXPECT_EQ(result[1], A);
    EXPECT_EQ(result[2], B);
}

TEST(SampleTest, GetCoordinatesWithNegativeFrameThrows)
{
    Sample sample("A", 3);

    EXPECT_THROW(
        sample.get_coordinates(std::vector<int>{-1}),
        std::out_of_range
    );
}

TEST(SampleTest, GetCoordinatesWithMixedValidAndInvalidFramesThrows)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A);

    EXPECT_THROW(
        sample.get_coordinates({0, 1, 3}),
        std::out_of_range
    );
}

// ==================================================
// Manual flag state preservation
// ==================================================

TEST(SampleTest, GrowingPreservesExistingManualFlags)
{
    Sample sample("A", 3);

    sample.add_coordinate(0, A, true);
    sample.add_coordinate(1, B, false);
    sample.add_coordinate(2, C, true);

    sample.set_size(6);

    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));
    EXPECT_TRUE(sample.get_manually_set(2));

    EXPECT_FALSE(sample.get_manually_set(3));
    EXPECT_FALSE(sample.get_manually_set(4));
    EXPECT_FALSE(sample.get_manually_set(5));
}

TEST(SampleTest, ShrinkingRemovesManualFlagsBeyondNewSize)
{
    Sample sample("A", 5);

    sample.add_coordinate(0, A, true);
    sample.add_coordinate(4, B, true);

    sample.set_size(2);

    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(1));
    EXPECT_FALSE(sample.get_manually_set(4));
}

TEST(SampleTest, ChangingManualFlagDoesNotChangeMissingCounter)
{
    Sample sample("A", 3);

    EXPECT_EQ(sample.get_missing_coordinates(), 3u);

    sample.set_manually(0, true);

    EXPECT_EQ(sample.get_missing_coordinates(), 3u);

    sample.set_manually(0, false);

    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

// ==================================================
// Floating point edge cases
// ==================================================

TEST(SampleTest, PositiveInfinityIsNotCountedAsMissing)
{
    Sample sample("A", 1);

    sample.add_coordinate(
        0,
        cv::Point2f(
            std::numeric_limits<float>::infinity(),
            20.0f
        )
    );

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, NegativeInfinityIsNotCountedAsMissing)
{
    Sample sample("A", 1);

    sample.add_coordinate(
        0,
        cv::Point2f(
            -std::numeric_limits<float>::infinity(),
            20.0f
        )
    );

    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, NaNInOnlyYComponentIsCountedAsMissing)
{
    Sample sample("A", 1);

    sample.add_coordinate(
        0,
        cv::Point2f(
            20.0f,
            std::numeric_limits<float>::quiet_NaN()
        )
    );

    EXPECT_EQ(sample.get_missing_coordinates(), 1u);
}

// ==================================================
// Repeated resizing regression tests
// ==================================================

TEST(SampleTest, RepeatedGrowingAndShrinkingKeepsMissingCounterCorrect)
{
    Sample sample("A", 5);

    sample.add_coordinate(0, A);
    sample.add_coordinate(1, B);

    for (int i = 0; i < 20; ++i)
    {
        sample.set_size(10);
        EXPECT_EQ(sample.get_missing_coordinates(), 8u);

        sample.set_size(3);
        EXPECT_EQ(sample.get_missing_coordinates(), 1u);

        sample.set_size(5);
        EXPECT_EQ(sample.get_missing_coordinates(), 3u);
    }
}

TEST(SampleTest, AddingCoordinateAfterShrinkingWorks)
{
    Sample sample("A", 5);

    sample.add_coordinate(4, C);
    sample.set_size(2);

    sample.add_coordinate(2, B);

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_coordinate(2), B);
    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, AddCoordinatesWithDifferentVectorSizesThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(
        sample.add_coordinates({0, 1, 2}, {A, B}),
        std::invalid_argument
    );
}

TEST(SampleTest, AddCoordinatesWithDifferentManualFlagSizesThrows)
{
    Sample sample("A", 2);

    EXPECT_THROW(
        sample.add_coordinates({0, 1}, {A, B}, {true}),
        std::invalid_argument
    );
}