#include <gtest/gtest.h>

#include "quappo/video_reader.hpp"

TEST(VideoReaderTest, InitiallyNotLoaded)
{
    VideoReader reader;

    EXPECT_FALSE(reader.is_loaded());
    EXPECT_EQ(reader.get_total_frames(), 0);
    EXPECT_DOUBLE_EQ(reader.get_total_time(), 0.0);
    EXPECT_DOUBLE_EQ(reader.get_fps(), 0.0);
    EXPECT_EQ(reader.get_video_width(), 0);
    EXPECT_EQ(reader.get_video_height(), 0);
    EXPECT_TRUE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.seek_frame(0).empty());
}

TEST(VideoReaderTest, MissingVideoDoesNotLoad)
{
    VideoReader reader;

    EXPECT_FALSE(reader.load_video("/definitely/missing/quappo.mp4"));
    EXPECT_FALSE(reader.is_loaded());
}
