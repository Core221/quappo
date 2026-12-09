#include <gtest/gtest.h>

#include "quappo/table/sample.hpp"

TEST(SampleTest, DefaultConstructionAndId)
{
    Sample sample;
    EXPECT_EQ(sample.get_id(), "");
    EXPECT_EQ(sample.size(), 0u);
    EXPECT_EQ(sample.get_missing_coordinates(), 0u);
}

TEST(SampleTest, ConstructWithIdAndSize)
{
    Sample sample("object-1", 3);

    EXPECT_EQ(sample.get_id(), "object-1");
    EXPECT_EQ(sample.size(), 3u);
    EXPECT_EQ(sample.get_missing_coordinates(), 3u);
}

TEST(SampleTest, SetIdAndSize)
{
    Sample sample;
    sample.set_id("renamed");
    sample.set_size(2);

    EXPECT_EQ(sample.get_id(), "renamed");
    EXPECT_EQ(sample.size(), 2u);
    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, AddAndRetrieveCoordinate)
{
    Sample sample("object-1");
    sample.add_coordinate(2, cv::Point2f(10.0f, 20.0f));

    EXPECT_EQ(sample.size(), 3u);
    EXPECT_FLOAT_EQ(sample.get_coordinate(2).x, 10.0f);
    EXPECT_FLOAT_EQ(sample.get_coordinate(2).y, 20.0f);
    EXPECT_EQ(sample.get_coordinates({0, 2}).size(), 2u);
}

TEST(SampleTest, AddCoordinateWithManualFlag)
{
    Sample sample("object-1");
    sample.add_coordinate(1, cv::Point2f(5.0f, 7.0f), true);

    EXPECT_TRUE(sample.get_manually_set(1));
    sample.set_manually(1, false);
    EXPECT_FALSE(sample.get_manually_set(1));
}

TEST(SampleTest, MissingCoordinateCount)
{
    const float nan = std::numeric_limits<float>::quiet_NaN();
    Sample sample("object-1", 2);

    EXPECT_EQ(sample.get_missing_coordinates(), 2u);

    sample.add_coordinate(0, cv::Point2f(1.0f, 2.0f));
    EXPECT_EQ(sample.get_missing_coordinates(), 1u);

    sample.add_coordinate(1, cv::Point2f(nan, nan));
    EXPECT_EQ(sample.get_missing_coordinates(), 2u);
}

TEST(SampleTest, MultipleCoordinatesAndManualFlags)
{
    Sample sample("object-1");
    std::vector<int> frames{0, 2};
    std::vector<cv::Point2f> coordinates{
        cv::Point2f(1.0f, 2.0f),
        cv::Point2f(3.0f, 4.0f)
    };
    std::vector<bool> manual{true, false};

    sample.add_coordinates(frames, coordinates, manual);

    EXPECT_TRUE(sample.get_manually_set(0));
    EXPECT_FALSE(sample.get_manually_set(2));
    EXPECT_EQ(sample.get_manually_set(frames), std::vector<bool>(manual));
}
