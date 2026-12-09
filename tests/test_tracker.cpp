#include <gtest/gtest.h>

#include "quappo/tracker/tracker.hpp"

TEST(TrackerTest, InitialStateAndAllVideosSelection)
{
    Tracker tracker;

    tracker.on_all_videos_selected_changed(true);
    tracker.on_tracker_changed(0);
    tracker.on_mask_settings_changed(MaskConfig{});

    SUCCEED();
}

TEST(TrackerTest, CreateWorkerThroughDatasetRequest)
{
    Tracker tracker;

    Dataset dataset("video.mp4", 2);
    tracker.on_table_datasets_to_tracker_changed({dataset});

    SUCCEED();
}

TEST(TrackerTest, StartAndStopSingleTrackerWorker)
{
    Tracker tracker;

    Dataset dataset("video.mp4", 2);
    tracker.on_table_datasets_to_tracker_changed({dataset});
    tracker.on_start_stop_tracker_button_clicked("video.mp4");

    SUCCEED();
}

TEST(TrackerTest, ProgressChangedIsAccepted)
{
    Tracker tracker;

    tracker.on_progress_changed("video.mp4", 0.25f);
    tracker.on_progress_changed("video.mp4", 0.75f);

    SUCCEED();
}
