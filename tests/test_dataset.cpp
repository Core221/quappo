#include <gtest/gtest.h>

#include "quappo/table/dataset.hpp"

TEST(DatasetTest, DefaultConstruction)
{
    Dataset dataset;
    EXPECT_EQ(dataset.size(), 0u);
    EXPECT_EQ(dataset.get_id(), "");
    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetTest, IdAndSize)
{
    Dataset dataset("run-1", 4);

    EXPECT_EQ(dataset.get_id(), "run-1");
    EXPECT_EQ(dataset.size(), 4u);
    EXPECT_EQ(dataset.get_times().size(), 4u);

    dataset.set_id("run-2");
    EXPECT_EQ(dataset.get_id(), "run-2");
}

TEST(DatasetTest, AddAndRetrieveCoordinate)
{
    Dataset dataset;
    dataset.add_coordinate("A", 2, cv::Point2f(12.0f, 34.0f), true);

    EXPECT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_EQ(dataset.size(), 1u);

    const cv::Point2f coordinate = dataset.get_coordinate_from_sample("A", 2);
    EXPECT_FLOAT_EQ(coordinate.x, 12.0f);
    EXPECT_FLOAT_EQ(coordinate.y, 34.0f);

    Sample* sample = dataset.get_sample("A");
    ASSERT_NE(sample, nullptr);
    EXPECT_TRUE(sample->get_manually_set(2));
}

TEST(DatasetTest, AddSampleAtIndex)
{
    Dataset dataset;
    dataset.add_sample("B", 0);
    dataset.add_sample("A", 0);

    const std::vector<std::string> ids = dataset.get_sample_ids();
    ASSERT_EQ(ids.size(), 2u);
    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "B");
}

TEST(DatasetTest, RemoveSamples)
{
    Dataset dataset;
    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.remove_sample("A");
    EXPECT_FALSE(dataset.sample_id_exist("A"));
    EXPECT_TRUE(dataset.sample_id_exist("B"));

    dataset.remove_sample(0);
    EXPECT_TRUE(dataset.get_samples().empty());
}

TEST(DatasetTest, SetAndRetrieveTimes)
{
    Dataset dataset;
    dataset.add_time(2, 1.25);

    EXPECT_DOUBLE_EQ(dataset.get_time(2), 1.25);
    EXPECT_DOUBLE_EQ(dataset.get_time(-1), 0.0);
    EXPECT_DOUBLE_EQ(dataset.get_time(100), 0.0);

    dataset.get_times()[2] = 2.5;
    EXPECT_DOUBLE_EQ(dataset.get_time(2), 2.5);
}

TEST(DatasetTest, SetSizeResizesSamples)
{
    Dataset dataset;
    dataset.add_sample("A");
    dataset.set_size(3);

    EXPECT_EQ(dataset.get_time(2), 0.0);
    ASSERT_NE(dataset.get_sample("A"), nullptr);
    EXPECT_EQ(dataset.get_sample("A")->size(), 3u);
}

TEST(DatasetTest, SetSampleIds)
{
    Dataset dataset;
    dataset.set_sample_ids({"one", "two"});

    EXPECT_TRUE(dataset.sample_id_exist("one"));
    EXPECT_TRUE(dataset.sample_id_exist("two"));
    EXPECT_EQ(dataset.size(), 2u);
}

TEST(DatasetTest, CountMissingCoordinates)
{
    Dataset dataset;
    dataset.add_coordinate("A", 0, cv::Point2f(1.0f, 2.0f));
    dataset.add_sample("B");

    EXPECT_EQ(dataset.count_missing_coordinates(), 0u);
}
