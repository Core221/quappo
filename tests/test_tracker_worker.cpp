#include <gtest/gtest.h>

#include "quappo/tracker/tracker_worker.hpp"

TEST(TrackerWorkerTest, InitialState)
{
    TrackerWorker worker("video.mp4");

    EXPECT_EQ(worker.get_video_path(), "video.mp4");
    EXPECT_FALSE(worker.is_running());
    EXPECT_EQ(worker.get_current_frame(), 0u);
    EXPECT_FLOAT_EQ(worker.get_progress(), 0.0f);
}

TEST(TrackerWorkerTest, SetBasicState)
{
    TrackerWorker worker("first.mp4");

    worker.set_video_path("second.mp4");
    worker.set_current_frame(12);
    worker.set_progress(0.75f);

    Dataset dataset("dataset", 3);
    worker.set_dataset(dataset);

    EXPECT_EQ(worker.get_video_path(), "second.mp4");
    EXPECT_EQ(worker.get_current_frame(), 12u);
    EXPECT_FLOAT_EQ(worker.get_progress(), 0.75f);
    EXPECT_EQ(worker.get_dataset().get_id(), "dataset");
}
