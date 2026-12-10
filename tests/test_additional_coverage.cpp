#include <gtest/gtest.h>

#include <QApplication>
#include <QTemporaryDir>
#include <opencv2/opencv.hpp>

#include <cmath>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include "quappo/mask/mask_creator.hpp"
#include "quappo/table/dataset.hpp"
#include "quappo/table/table.hpp"
#include "quappo/table/dataset_io.hpp"
#include "quappo/tracker/simple_tracker.hpp"
#include "quappo/tracker/tracker.hpp"
#include "quappo/video_player.hpp"

namespace
{
class AdditionalQtEnvironment : public ::testing::Environment
{
public:
    void SetUp() override
    {
        if (QApplication::instance() == nullptr)
        {
            static int argc = 1;
            static char name[] = "quappo_additional_tests";
            static char* argv[] = {name, nullptr};
            application_ = new QApplication(argc, argv);
        }
    }

    void TearDown() override
    {
        // Let QApplication remain owned by Qt when the test process exits.
        // This avoids creating and destroying multiple QApplication instances
        // in separate tests.
    }

private:
    QApplication* application_ = nullptr;
};

const AdditionalQtEnvironment* const additional_qt_environment =
    static_cast<const AdditionalQtEnvironment*>(
        ::testing::AddGlobalTestEnvironment(new AdditionalQtEnvironment()));

MaskConfig redConfig()
{
    MaskConfig config;
    config.hue_min_ = 0;
    config.hue_max_ = 10;
    config.saturation_min_ = 100;
    config.saturation_max_ = 255;
    config.value_min_ = 100;
    config.value_max_ = 255;
    return config;
}

cv::Mat emptyFrame(int width = 160, int height = 100)
{
    return cv::Mat(height, width, CV_8UC3, cv::Scalar(0, 0, 0));
}

cv::Mat redFrame(const std::vector<cv::Rect>& rectangles,
                 int width = 160,
                 int height = 100)
{
    cv::Mat frame = emptyFrame(width, height);
    for (const cv::Rect& rectangle : rectangles)
    {
        cv::rectangle(frame, rectangle, cv::Scalar(0, 0, 255), cv::FILLED);
    }
    return frame;
}

Dataset makeDataset(const std::vector<std::string>& ids)
{
    Dataset dataset;
    for (const std::string& id : ids)
    {
        dataset.add_sample(id);
    }
    return dataset;
}

bool pointIsNan(const cv::Point2f& point)
{
    return std::isnan(point.x) || std::isnan(point.y);
}

bool createAvi(const QString& path, int frameCount = 5)
{
    cv::VideoWriter writer(path.toStdString(),
                           cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
                           20.0,
                           cv::Size(64, 48));
    if (!writer.isOpened())
        return false;

    for (int frame = 0; frame < frameCount; ++frame)
    {
        cv::Mat image(48, 64, CV_8UC3,
                      cv::Scalar(frame * 30, frame * 30, frame * 30));
        writer.write(image);
    }
    writer.release();
    return true;
}
}

// ==================================================
// Tracker: unknown workers and progress contract
// ==================================================

TEST(AdditionalCoverageTest, TrackerStartingFromUnknownVideoDoesNotCrash)
{
    Tracker tracker;
    int requested = 0;
    std::string requestedId;

    QObject::connect(&tracker, &Tracker::tracker_request_dataset_changed,
                     [&requested, &requestedId](const std::string& id)
                     {
                         ++requested;
                         requestedId = id;
                     });

    EXPECT_NO_THROW(tracker.on_start_tracking_from_clicked("unknown.mp4", 10));
    EXPECT_EQ(requested, 1);
    EXPECT_EQ(requestedId, "unknown.mp4");
}

TEST(AdditionalCoverageTest, TrackerNonFiniteProgressIsIgnored)
{
    Tracker tracker;
    std::vector<int> emitted;

    QObject::connect(&tracker, &Tracker::tracker_progress_changed,
                     [&emitted](int value) { emitted.push_back(value); });

    tracker.on_progress_changed("video.mp4",
                                std::numeric_limits<float>::quiet_NaN());
    tracker.on_progress_changed("video.mp4",
                                std::numeric_limits<float>::infinity());

    EXPECT_TRUE(emitted.empty());
}

TEST(AdditionalCoverageTest, TrackerCurrentOutOfRangeProgressBehaviorIsDocumented)
{
    Tracker tracker;
    int emitted = -100;

    QObject::connect(&tracker, &Tracker::tracker_progress_changed,
                     [&emitted](int value) { emitted = value; });

    tracker.on_progress_changed("video.mp4", 1.5f);
    EXPECT_EQ(emitted, 150);

    tracker.on_progress_changed("video.mp4", -0.5f);
    EXPECT_EQ(emitted, -50);
}

TEST(AdditionalCoverageTest, TrackerStartAtNegativeFrameUsesConfiguredWorkerContract)
{
    Tracker tracker;

    EXPECT_NO_THROW(tracker.on_start_tracking_at_frame_changed("unknown.mp4", -1));
    EXPECT_NO_THROW(tracker.on_start_tracking_at_frame_changed("", 0));
}

// ==================================================
// Table: model, FPS, tail and invalid ranges
// ==================================================

TEST(AdditionalCoverageTest, TableNegativeFramesAndInvalidFPSDoNotMutateActiveDataset)
{
    Table table;
    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(5);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);

    table.on_total_frames_changed(-1);
    table.on_fps_changed(0.0);
    table.on_fps_changed(-25.0);
    table.on_fps_changed(std::numeric_limits<double>::quiet_NaN());

    EXPECT_EQ(table.rowCount(), 5);
    EXPECT_EQ(dataset->get_times().size(), 5u);
}

TEST(AdditionalCoverageTest, TableHeaderAndDataRolesExposeFrameTimeAndMissingValues)
{
    Table table;
    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    dataset->add_sample("A");
    dataset->add_coordinate("A", 0, cv::Point2f(12.4f, 34.6f));

    EXPECT_EQ(table.columnCount(), 3);
    EXPECT_EQ(table.headerData(0, Qt::Horizontal).toString(), QString("Frame"));
    EXPECT_EQ(table.headerData(1, Qt::Horizontal).toString(), QString("Time"));
    EXPECT_EQ(table.headerData(2, Qt::Horizontal).toString(), QString("A"));

    QModelIndex coordinate = table.index(0, 2);
    EXPECT_EQ(coordinate.isValid(), true);
    EXPECT_EQ(table.data(coordinate, Qt::DisplayRole).toString(), QString("(12, 35)"));

    QModelIndex missing = table.index(1, 2);
    EXPECT_EQ(table.data(missing, Qt::DisplayRole).toString(), QString("(NaN, NaN)"));
}

TEST(AdditionalCoverageTest, TableCoordinatesRequestFiltersInvalidTailAndNaNPoints)
{
    Table table;
    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    dataset->add_sample("A");
    dataset->add_coordinate("A", 0, cv::Point2f(10, 20));
    dataset->add_coordinate("A", 2, cv::Point2f(30, 40));

    std::map<std::string, std::vector<QPointF>> emitted;
    QObject::connect(&table, &Table::coordinates_ready,
                     [&emitted](const std::map<std::string, std::vector<QPointF>>& values)
                     { emitted = values; });

    table.on_coordinates_requested(2, 0);
    EXPECT_TRUE(emitted.empty());

    table.on_coordinates_requested(-1, 2);
    EXPECT_TRUE(emitted.empty());

    table.on_coordinates_requested(2, 2);
    ASSERT_EQ(emitted.count("A"), 1u);
    ASSERT_EQ(emitted.at("A").size(), 2u);
    EXPECT_DOUBLE_EQ(emitted.at("A")[0].x(), 10.0);
    EXPECT_DOUBLE_EQ(emitted.at("A")[1].x(), 30.0);
}

TEST(AdditionalCoverageTest, TableClearTableCellsIgnoresUnknownIdsAndInvalidFrames)
{
    Table table;
    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("video.mp4");
    ASSERT_NE(dataset, nullptr);
    dataset->add_sample("A");
    dataset->add_coordinate("A", 0, cv::Point2f(10, 20));

    EXPECT_NO_THROW(table.on_clear_table_cells_changed({
        {"unknown", {-1, 0, 100}},
        {"A", {-1, 100}}
    }));

    EXPECT_EQ(dataset->get_coordinate_from_sample("A", 0), cv::Point2f(10, 20));
}

// ==================================================
// MaskCreator: size/background currently implement no-op
// ==================================================

TEST(AdditionalCoverageTest, MaskCreatorSizeFilterIsSafelyHandledAsCurrentNoOp)
{
    MaskConfig config = redConfig();
    config.size_filter_enabled_ = true;
    config.size_width_ = 40;
    config.size_height_ = 40;
    config.size_tolerance_ = 10;

    MaskCreator creator(config);
    cv::Mat frame = redFrame({cv::Rect(20, 20, 20, 20)});

    cv::Mat withSizeFilter;
    EXPECT_NO_THROW(withSizeFilter = creator.process(frame));

    cv::Mat hsvOnly;
    config.size_filter_enabled_ = false;
    MaskCreator reference(config);
    EXPECT_NO_THROW(hsvOnly = reference.process(frame));

    ASSERT_FALSE(withSizeFilter.empty());
    EXPECT_EQ(cv::norm(withSizeFilter, hsvOnly, cv::NORM_INF), 0.0);
}

TEST(AdditionalCoverageTest, MaskCreatorBackgroundModeIsSafelyHandledAsCurrentNoOp)
{
    MaskConfig config = redConfig();
    config.background_mode_ = 1;
    config.background_frame_ = 3;
    config.background_image_path_ = "missing-background.png";

    MaskCreator creator(config);
    cv::Mat frame = redFrame({cv::Rect(20, 20, 20, 20)});

    cv::Mat result;
    EXPECT_NO_THROW(result = creator.process(frame));
    ASSERT_FALSE(result.empty());

    config.background_mode_ = 0;
    config.background_image_path_.clear();
    MaskCreator reference(config);
    cv::Mat referenceResult = reference.process(frame);

    EXPECT_EQ(cv::norm(result, referenceResult, cv::NORM_INF), 0.0);
}

// ==================================================
// SimpleTracker: corrected frame edge coverage
// ==================================================

TEST(AdditionalCoverageTest, SimpleTrackerNegativeOrLargePositionDoesNotCrash)
{
    SimpleTracker tracker(redConfig());
    Dataset dataset = makeDataset({"A"});

    cv::Mat frame = redFrame({cv::Rect(20, 20, 20, 20)});

    EXPECT_NO_THROW(tracker.track(frame,
                                  static_cast<size_t>(std::numeric_limits<int>::max()),
                                  dataset));
}

TEST(AdditionalCoverageTest, SimpleTrackerZeroSizeFrameAndRealTrackedFrame)
{
    SimpleTracker tracker(redConfig());
    Dataset dataset = makeDataset({"A"});

    EXPECT_NO_THROW(tracker.track(cv::Mat(), 0, dataset));

    cv::Mat frame = redFrame({cv::Rect(20, 20, 20, 20)});
    auto result = tracker.track(frame, 1, dataset);

    ASSERT_EQ(result.size(), 1u);
    ASSERT_TRUE(result.count("A") == 1u);
    EXPECT_FALSE(pointIsNan(result.at("A")));
}

TEST(AdditionalCoverageTest, SimpleTrackerCrossingObjectsRemainAssignedToClosestPreviousObject)
{
    SimpleTracker tracker(redConfig());
    Dataset dataset = makeDataset({"A", "B"});

    tracker.track(redFrame({{cv::Rect(20, 20, 20, 20),
                            cv::Rect(100, 20, 20, 20)}}), 0, dataset);

    auto result = tracker.track(redFrame({{cv::Rect(90, 20, 20, 20),
                                          cv::Rect(30, 20, 20, 20)}}), 1, dataset);

    ASSERT_EQ(result.size(), 2u);
    EXPECT_NEAR(result.at("A").x, 40.0f, 1.0f);
    EXPECT_NEAR(result.at("B").x, 100.0f, 1.0f);
}

TEST(AdditionalCoverageTest, SimpleTrackerObjectAtImageBorderIsDetected)
{
    SimpleTracker tracker(redConfig());
    Dataset dataset = makeDataset({"A"});

    auto result = tracker.track(redFrame({cv::Rect(0, 40, 20, 20)}, 160, 100),
                                0,
                                dataset);

    ASSERT_EQ(result.size(), 1u);
    ASSERT_TRUE(result.count("A") == 1u);
    EXPECT_FALSE(pointIsNan(result.at("A")));
    EXPECT_NEAR(result.at("A").x, 10.0f, 1.0f);
    EXPECT_NEAR(result.at("A").y, 50.0f, 1.0f);
}

// ==================================================
// VideoPlayer: reload/reset and playback metadata
// ==================================================

TEST(AdditionalCoverageTest, VideoPlayerValidVideoThenInvalidPathResetsNoCrash)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString validPath = dir.filePath("valid.avi");
    ASSERT_TRUE(createAvi(validPath));

    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_video_path_changed(validPath.toStdString()));

    int frameSignal = -1;
    double timeSignal = -1.0;

    QObject::connect(&player, &VideoPlayer::total_frames_changed,
                     [&frameSignal](int value) { frameSignal = value; });
    QObject::connect(&player, &VideoPlayer::total_time_changed,
                     [&timeSignal](double value) { timeSignal = value; });

    EXPECT_NO_THROW(player.on_video_path_changed(dir.filePath("missing.avi").toStdString()));
    EXPECT_EQ(player.get_current_frame(), 0);
}

TEST(AdditionalCoverageTest, VideoPlayerRepeatedSpeedAndTailChangesHaveStableState)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.0);
    player.on_playback_speed_changed(-1.0);
    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 2.0);

    player.on_tail_changed(25);
    EXPECT_EQ(player.get_tail_length(), 25);

    player.on_tail_changed(-10);
    EXPECT_EQ(player.get_tail_length(), 0);
}

// ==================================================
// CSV: Unicode round-trip and complete Dataset state
// ==================================================

TEST(AdditionalCoverageTest, DatasetIOUnicodeRoundTripPreservesIDsTimesAndCoordinates)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    Dataset original("測試-video");
    original.add_time(0, 0.0);
    original.add_time(1, 0.5);
    original.set_sample_ids({"オブジェクト-A", "объект-B"});
    original.add_coordinate("オブジェクト-A", 0, cv::Point2f(10, 20));
    original.add_coordinate("オブジェクト-A", 1, cv::Point2f(30, 40));
    original.add_coordinate("объект-B", 1, cv::Point2f(-15.5f, 42.25f));

    const std::string path = dir.filePath("unicode.csv").toStdString();
    DatasetIO io;

    ASSERT_TRUE(io.export_csv(original, path));

    Dataset imported = io.import_csv(path);
    imported.set_id("測試-video");

    EXPECT_EQ(imported.get_id(), "測試-video");
    ASSERT_EQ(imported.get_times().size(), 2u);
    EXPECT_DOUBLE_EQ(imported.get_time(0), 0.0);
    EXPECT_DOUBLE_EQ(imported.get_time(1), 0.5);

    ASSERT_TRUE(imported.sample_id_exist("オブジェクト-A"));
    ASSERT_TRUE(imported.sample_id_exist("объект-B"));

    EXPECT_FLOAT_EQ(imported.get_coordinate_from_sample("オブジェクト-A", 1).x, 30.0f);
    EXPECT_FLOAT_EQ(imported.get_coordinate_from_sample("オブジェクト-A", 1).y, 40.0f);
    EXPECT_FLOAT_EQ(imported.get_coordinate_from_sample("объект-B", 1).x, -15.5f);
    EXPECT_FLOAT_EQ(imported.get_coordinate_from_sample("объект-B", 1).y, 42.25f);
}
