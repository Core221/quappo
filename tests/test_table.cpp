#include <gtest/gtest.h>

#include "quappo/table/table.hpp"

TEST(TableTest, EmptyTableHasNoRowsOrColumns)
{
    Table table;

    EXPECT_EQ(table.rowCount(), 0);
    EXPECT_EQ(table.columnCount(), 0);
    EXPECT_TRUE(table.get_datasets().empty());
}

TEST(TableTest, CreateAndSelectDatasetByVideoPath)
{
    Table table;

    table.on_video_path_changed("video_A.mp4");

    ASSERT_EQ(table.get_datasets().size(), 1u);
    EXPECT_EQ(table.get_datasets()[0].get_id(), "video_A.mp4");
    EXPECT_NE(table.get_dataset("video_A.mp4"), nullptr);
    EXPECT_EQ(table.rowCount(), 0);
}

TEST(TableTest, DatasetCanBeSelectedAndResized)
{
    Table table;
    table.on_video_path_changed("video.mp4");

    table.on_total_frames_changed(5);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    EXPECT_EQ(table.rowCount(), 5);
}

TEST(TableTest, SampleOperationsAndMissingCount)
{
    Table table;
    table.on_video_path_changed("video.mp4");

    table.on_sample_added_changed(0, false);
    table.on_sample_id_changed(0, "Object A");

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    ASSERT_TRUE(dataset->sample_id_exist("Object A"));

    table.on_sample_removed_changed(0);
}

TEST(TableTest, FPSUpdatesDatasetTimes)
{
    Table table;
    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(4);

    table.on_fps_changed(2.0);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    EXPECT_DOUBLE_EQ(dataset->get_time(0), 0.0);
    EXPECT_DOUBLE_EQ(dataset->get_time(1), 0.5);
    EXPECT_DOUBLE_EQ(dataset->get_time(3), 1.5);
}
