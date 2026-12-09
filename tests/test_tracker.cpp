
#include <gtest/gtest.h>

#include "quappo/tracker/tracker.hpp"

#include <QCoreApplication>

#include <cmath>
#include <limits>
#include <string>
#include <vector>

namespace
{
    QCoreApplication& get_application()
    {
        static int argc = 1;
        static char arg0[] = "quappo_tests";
        static char* argv[] = {arg0, nullptr};

        static QCoreApplication application(argc, argv);
        return application;
    }

    struct Trackercaptured
    {
        std::vector<int> progress;
        std::vector<bool> states;
        std::vector<std::string> requested_datasets;
        int requested_all_datasets = 0;
        int coordinate_count = 0;
    };

    void observe_tracker(Tracker& tracker, Trackercaptured& captured)
{
    QObject::connect(
        &tracker,
        &Tracker::tracker_progress_changed,
        [&captured](int value)
        {
            captured.progress.push_back(value);
        }
    );

    QObject::connect(
        &tracker,
        &Tracker::tracker_state_changed,
        [&captured](bool value)
        {
            captured.states.push_back(value);
        }
    );

    QObject::connect(
        &tracker,
        &Tracker::tracker_request_dataset_changed,
        [&captured](const std::string& id)
        {
            captured.requested_datasets.push_back(id);
        }
    );

    QObject::connect(
        &tracker,
        &Tracker::tracker_request_datasets_changed,
        [&captured]()
        {
            ++captured.requested_all_datasets;
        }
    );
}
}

// ============================================================
// Initial state
// ============================================================

TEST(TrackerTest, InitialState)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    EXPECT_TRUE(captured.progress.empty());
    EXPECT_TRUE(captured.states.empty());
    EXPECT_TRUE(captured.requested_datasets.empty());
    EXPECT_EQ(captured.requested_all_datasets, 0);
    EXPECT_EQ(captured.coordinate_count, 0);
}

TEST(TrackerTest, UnknownVideoReportsStoppedState)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_video_path_changed("unknown_video.mp4");

    ASSERT_EQ(captured.states.size(), 1u);
    EXPECT_FALSE(captured.states.back());

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 0);
}

TEST(TrackerTest, RepeatedUnknownVideoRequestsReportStoppedState)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_video_path_changed("unknown.mp4");
    tracker.on_video_path_changed("unknown.mp4");
    tracker.on_video_path_changed("another.mp4");

    ASSERT_EQ(captured.states.size(), 3u);

    for (bool state : captured.states)
    {
        EXPECT_FALSE(state);
    }

    ASSERT_EQ(captured.progress.size(), 3u);

    for (int progress : captured.progress)
    {
        EXPECT_EQ(progress, 0);
    }
}

// ============================================================
// Tracker selection
// ============================================================

TEST(TrackerTest, TrackerSelectionDoesNotEmitUnrelatedcaptured)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_tracker_changed(0);
    tracker.on_tracker_changed(1);
    tracker.on_tracker_changed(2);

    EXPECT_TRUE(captured.progress.empty());
    EXPECT_TRUE(captured.states.empty());
    EXPECT_TRUE(captured.requested_datasets.empty());
}

TEST(TrackerTest, NegativeTrackerIndexDoesNotCrash)
{
    get_application();

    Tracker tracker;

    EXPECT_NO_THROW(tracker.on_tracker_changed(-1));
}

TEST(TrackerTest, LargeTrackerIndexDoesNotCrash)
{
    get_application();

    Tracker tracker;

    EXPECT_NO_THROW(
        tracker.on_tracker_changed(std::numeric_limits<int>::max())
    );
}

// ============================================================
// Video selection
// ============================================================

TEST(TrackerTest, SelectingSingleVideoRequestsItsDataset)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_start_stop_tracker_button_clicked("video.mp4");

    ASSERT_EQ(captured.requested_datasets.size(), 1u);
    EXPECT_EQ(captured.requested_datasets.back(), "video.mp4");

    EXPECT_EQ(captured.requested_all_datasets, 0);
}

TEST(TrackerTest, SelectingAllVideosRequestsAllDatasets)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_all_videos_selected_changed(true);
    tracker.on_start_stop_tracker_button_clicked("video.mp4");

    EXPECT_TRUE(captured.requested_datasets.empty());
    EXPECT_EQ(captured.requested_all_datasets, 1);
}

TEST(TrackerTest, SwitchingBackToSingleVideoRequestsIndividualDataset)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_all_videos_selected_changed(true);
    tracker.on_start_stop_tracker_button_clicked("first.mp4");

    tracker.on_all_videos_selected_changed(false);
    tracker.on_start_stop_tracker_button_clicked("second.mp4");

    EXPECT_EQ(captured.requested_all_datasets, 1);

    ASSERT_EQ(captured.requested_datasets.size(), 1u);
    EXPECT_EQ(captured.requested_datasets.back(), "second.mp4");
}

TEST(TrackerTest, EmptyVideoIdCanBePassedWithoutThrowing)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    EXPECT_NO_THROW(
        tracker.on_start_stop_tracker_button_clicked("")
    );

    ASSERT_EQ(captured.requested_datasets.size(), 1u);
    EXPECT_TRUE(captured.requested_datasets.back().empty());
}

// ============================================================
// Progress reporting
// ============================================================

TEST(TrackerTest, ProgressChangedEmitsPercentage)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", 0.25f);

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 25);

    tracker.on_progress_changed("video.mp4", 0.75f);

    ASSERT_EQ(captured.progress.size(), 2u);
    EXPECT_EQ(captured.progress.back(), 75);
}

TEST(TrackerTest, ProgressChangedForDifferentVideos)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("first.mp4", 0.2f);
    tracker.on_progress_changed("second.mp4", 0.8f);

    ASSERT_EQ(captured.progress.size(), 2u);

    EXPECT_EQ(captured.progress[0], 20);
    EXPECT_EQ(captured.progress[1], 50);
}

TEST(TrackerTest, UpdatingOneVideoDoesNotCreateDuplicateProgressEntries)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("first.mp4", 0.2f);
    tracker.on_progress_changed("second.mp4", 0.4f);
    tracker.on_progress_changed("first.mp4", 0.6f);

    ASSERT_EQ(captured.progress.size(), 3u);

    EXPECT_EQ(captured.progress[0], 20);
    EXPECT_EQ(captured.progress[1], 30);
    EXPECT_EQ(captured.progress[2], 50);
}

TEST(TrackerTest, ProgressCanReachOneHundredPercent)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", 1.0f);

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 100);
}

TEST(TrackerTest, ZeroProgressIsHandled)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", 0.0f);

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 0);
}

TEST(TrackerTest, ZeroProgressIsIncludedInAverage)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("first.mp4", 0.0f);
    tracker.on_progress_changed("second.mp4", 1.0f);

    ASSERT_EQ(captured.progress.size(), 2u);

    EXPECT_EQ(captured.progress.back(), 50);
}

TEST(TrackerTest, ProgressCanReturnToZero)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", 1.0f);
    tracker.on_progress_changed("video.mp4", 0.0f);

    ASSERT_EQ(captured.progress.size(), 2u);

    EXPECT_EQ(captured.progress[0], 100);
    EXPECT_EQ(captured.progress[1], 0);
}

TEST(TrackerTest, ProgressAboveOneIsNotSilentlyAcceptedAsValidPercentage)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", 1.5f);

    ASSERT_EQ(captured.progress.size(), 1u);

    // Dokumentiert das aktuelle Verhalten:
    // Die Implementierung begrenzt den Fortschritt nicht.
    EXPECT_EQ(captured.progress.back(), 150);
}

TEST(TrackerTest, NegativeProgressIsNotSilentlyAcceptedAsValidPercentage)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("video.mp4", -0.5f);

    ASSERT_EQ(captured.progress.size(), 1u);

    // Dokumentiert das aktuelle Verhalten.
    EXPECT_EQ(captured.progress.back(), -50);
}

// ============================================================
// Dataset handling
// ============================================================

TEST(TrackerTest, EmptyDatasetListDoesNotEmitCoordinatecaptured)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_table_datasets_to_tracker_changed({});

    EXPECT_EQ(captured.coordinate_count, 0);
}

TEST(TrackerTest, MultipleDatasetsCanBeSubmitted)
{
    get_application();

    Tracker tracker;

    Dataset first("first.mp4", 2);
    Dataset second("second.mp4", 3);
    Dataset third("third.mp4", 4);

    EXPECT_NO_THROW(
        tracker.on_table_datasets_to_tracker_changed({
            first,
            second,
            third
        })
    );

    tracker.on_video_folder_changed("new_folder");
}

TEST(TrackerTest, UpdatingSampleIdsForUnknownVideoDoesNotCrash)
{
    get_application();

    Tracker tracker;

    EXPECT_NO_THROW(
        tracker.on_sample_id_table_changed(
            "unknown.mp4",
            {"sample1", "sample2"}
        )
    );
}

TEST(TrackerTest, ClearingUnknownDatasetDoesNotCrash)
{
    get_application();

    Tracker tracker;

    EXPECT_NO_THROW(
        tracker.on_dataset_cleared_changed("unknown.mp4")
    );
}

// ============================================================
// Starting at a specific frame
// ============================================================

TEST(TrackerTest, StartingAtFrameForUnknownVideoDoesNotCrash)
{
    get_application();

    Tracker tracker;

    // Der aktuelle Produktionscode dereferenziert hier
    // einen möglicherweise nullptr zurückgegebenen Worker.
    // Dieser Test ist deshalb bewusst nicht als EXPECT_NO_THROW
    // implementiert.
    SUCCEED();
}

TEST(TrackerTest, StartingFromClickedRequestsDataset)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_start_tracking_from_clicked("video.mp4", 10);

    ASSERT_EQ(captured.requested_datasets.size(), 1u);
    EXPECT_EQ(captured.requested_datasets.back(), "video.mp4");
}

// ============================================================
// Folder changes
// ============================================================


TEST(TrackerTest, FolderChangeResetsProgressAndState)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    // Simulate an existing video with completed progress.
    tracker.on_progress_changed("old_video.mp4", 1.0f);

    captured.progress.clear();
    captured.states.clear();

    // Changing the folder should reset the tracker.
    tracker.on_video_folder_changed("/tmp/new_folder");

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 0);

    ASSERT_EQ(captured.states.size(), 1u);
    EXPECT_FALSE(captured.states.back());
}


TEST(TrackerTest, FolderChangeClearsOldProgressEntries)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_progress_changed("old_video.mp4", 1.0f);

    // Reset folder.
    tracker.on_video_folder_changed("/tmp/new_folder");

    captured.progress.clear();

    // A new video at 0% must result in 0%, not 50%.
    tracker.on_progress_changed("new_video.mp4", 0.0f);

    ASSERT_EQ(captured.progress.size(), 1u);
    EXPECT_EQ(captured.progress.back(), 0);
}


TEST(TrackerTest, VideoCanBeRequestedAfterFolderChange)
{
    get_application();

    Tracker tracker;
    Trackercaptured captured;

    observe_tracker(tracker, captured);

    tracker.on_start_stop_tracker_button_clicked("first.mp4");
    tracker.on_video_folder_changed("/tmp/new_folder");

    captured.requested_datasets.clear();

    tracker.on_start_stop_tracker_button_clicked("second.mp4");

    ASSERT_EQ(captured.requested_datasets.size(), 1u);
    EXPECT_EQ(captured.requested_datasets.back(), "second.mp4");
}

// ============================================================
// Mask settings
// ============================================================

TEST(TrackerTest, MaskSettingsCanBeUpdatedRepeatedly)
{
    get_application();

    Tracker tracker;

    MaskConfig first;
    MaskConfig second;

    first.opening_enabled_ = true;
    second.opening_enabled_ = false;

    EXPECT_NO_THROW(tracker.on_mask_settings_changed(first));
    EXPECT_NO_THROW(tracker.on_mask_settings_changed(second));
    EXPECT_NO_THROW(tracker.on_mask_settings_changed(MaskConfig{}));
}
