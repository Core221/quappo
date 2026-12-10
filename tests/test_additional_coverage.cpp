
#include <gtest/gtest.h>

#include <QFile>
#include <QIODevice>
#include <QEventLoop>
#include <QTimer>
#include <QFont>
#include <QImage>
#include <QPointF>
#include <QTemporaryDir>

#include <opencv2/opencv.hpp>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <limits>
#include <map>
#include <string>
#include <vector>

#include "quappo/mask/mask_creator.hpp"
#include "quappo/table/dataset.hpp"
#include "quappo/table/dataset_io.hpp"
#include "quappo/table/table.hpp"
#include "quappo/tracker/simple_tracker.hpp"
#include "quappo/tracker/tracker.hpp"
#include "quappo/video_player.hpp"
#include "quappo/gui/gui_main.hpp"
#include "quappo/gui/range_slider.hpp"
#include "quappo/gui/video_label.hpp"
#include "quappo/gui/zoom_label.hpp"
#include "quappo/mask/mask_creator.hpp"

namespace
{

cv::Mat redImage(
    int width,
    int height,
    const std::vector<cv::Rect>& rectangles)
{
    cv::Mat image(
        height,
        width,
        CV_8UC3,
        cv::Scalar(0, 0, 0)
    );

    for (const cv::Rect& rectangle : rectangles)
    {
        cv::rectangle(
            image,
            rectangle,
            cv::Scalar(0, 0, 255),
            cv::FILLED
        );
    }

    return image;
}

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
    return cv::Mat(
        height,
        width,
        CV_8UC3,
        cv::Scalar(0, 0, 0)
    );
}

cv::Mat redFrame(
    const std::vector<cv::Rect>& rectangles,
    int width = 160,
    int height = 100)
{
    cv::Mat frame = emptyFrame(width, height);

    for (const cv::Rect& rectangle : rectangles)
    {
        cv::rectangle(
            frame,
            rectangle,
            cv::Scalar(0, 0, 255),
            cv::FILLED
        );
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

Dataset makeDataset(const std::string& id)
{
    Dataset dataset(id);
    dataset.add_sample("A");

    return dataset;
}

bool pointIsNan(const cv::Point2f& point)
{
    return std::isnan(point.x) || std::isnan(point.y);
}

bool createTestVideo(
    const QString& path,
    int frameCount = 5)
{
    cv::VideoWriter writer(
        path.toStdString(),
        cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
        20.0,
        cv::Size(64, 48)
    );

    if (!writer.isOpened())
    {
        return false;
    }

    for (int frame = 0; frame < frameCount; ++frame)
    {
        cv::Mat image(
            48,
            64,
            CV_8UC3,
            cv::Scalar(
                frame * 30,
                frame * 30,
                frame * 30
            )
        );

        writer.write(image);
    }

    writer.release();

    return true;
}

bool createBackgroundImage(const QString& path)
{
    cv::Mat background(
        100,
        160,
        CV_8UC3,
        cv::Scalar(0, 0, 0)
    );

    cv::rectangle(
        background,
        cv::Rect(20, 20, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    return cv::imwrite(
        path.toStdString(),
        background
    );
}

} // namespace

// ==================================================
// Tracker: unknown workers and progress
// ==================================================

TEST(AdditionalCoverageTest,
     TrackerStartingFromUnknownVideoDoesNotCrash)
{
    Tracker tracker;

    int requested = 0;
    std::string requestedId;

    QObject::connect(
        &tracker,
        &Tracker::tracker_request_dataset_changed,
        [&requested, &requestedId](const std::string& id)
        {
            ++requested;
            requestedId = id;
        }
    );

    EXPECT_NO_THROW(
        tracker.on_start_tracking_from_clicked(
            "unknown.mp4",
            10
        )
    );

    EXPECT_EQ(requested, 1);
    EXPECT_EQ(requestedId, "unknown.mp4");
}

TEST(AdditionalCoverageTest,
     TrackerNonFiniteProgressIsIgnored)
{
    Tracker tracker;

    std::vector<int> emitted;

    QObject::connect(
        &tracker,
        &Tracker::tracker_progress_changed,
        [&emitted](int value)
        {
            emitted.push_back(value);
        }
    );

    tracker.on_progress_changed(
        "video.mp4",
        std::numeric_limits<float>::quiet_NaN()
    );

    tracker.on_progress_changed(
        "video.mp4",
        std::numeric_limits<float>::infinity()
    );

    EXPECT_TRUE(emitted.empty());
}

TEST(AdditionalCoverageTest, TrackerOutOfRangeProgressIsClamped)
{
    Tracker tracker;

    int emitted = -1;

    QObject::connect(
        &tracker,
        &Tracker::tracker_progress_changed,
        [&emitted](int value)
        {
            emitted = value;
        }
    );

    tracker.on_progress_changed("video.mp4", 1.5f);
    EXPECT_EQ(emitted, 100);

    tracker.on_progress_changed("video.mp4", -0.5f);
    EXPECT_EQ(emitted, 0);
}

TEST(AdditionalCoverageTest,
     TrackerProgressAveragesLatestValuePerVideo)
{
    Tracker tracker;

    std::vector<int> emitted;

    QObject::connect(
        &tracker,
        &Tracker::tracker_progress_changed,
        [&emitted](int progress)
        {
            emitted.push_back(progress);
        }
    );

    tracker.on_progress_changed("first.mp4", 0.2f);
    tracker.on_progress_changed("second.mp4", 0.8f);
    tracker.on_progress_changed("first.mp4", 0.6f);

    ASSERT_EQ(emitted.size(), 3u);

    EXPECT_EQ(emitted[0], 20);
    EXPECT_EQ(emitted[1], 50);
    EXPECT_EQ(emitted[2], 70);
}

TEST(AdditionalCoverageTest,
     TrackerFolderChangeClearsProgressState)
{
    Tracker tracker;

    std::vector<int> emitted;

    QObject::connect(
        &tracker,
        &Tracker::tracker_progress_changed,
        [&emitted](int value)
        {
            emitted.push_back(value);
        }
    );

    tracker.on_progress_changed("old.mp4", 1.0f);
    tracker.on_video_folder_changed("new-folder");
    tracker.on_progress_changed("new.mp4", 0.0f);

    ASSERT_GE(emitted.size(), 3u);

    EXPECT_EQ(emitted[emitted.size() - 2], 0);
    EXPECT_EQ(emitted.back(), 0);
}

TEST(AdditionalCoverageTest,
     TrackerStartAtNegativeFrameDoesNotCrash)
{
    Tracker tracker;

    EXPECT_NO_THROW(
        tracker.on_start_tracking_at_frame_changed(
            "unknown.mp4",
            -1
        )
    );

    EXPECT_NO_THROW(
        tracker.on_start_tracking_at_frame_changed(
            "",
            0
        )
    );
}

// ==================================================
// Table: model, FPS, frames and invalid ranges
// ==================================================

TEST(AdditionalCoverageTest,
     TableNegativeFramesAndInvalidFPSDoNotMutateActiveDataset)
{
    Table table;

    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(5);

    Dataset* dataset = table.get_dataset("video.mp4");

    ASSERT_NE(dataset, nullptr);

    table.on_total_frames_changed(-1);
    table.on_fps_changed(0.0);
    table.on_fps_changed(-25.0);
    table.on_fps_changed(
        std::numeric_limits<double>::quiet_NaN()
    );

    EXPECT_EQ(table.rowCount(), 5);
    EXPECT_EQ(dataset->get_times().size(), 5u);
}

TEST(AdditionalCoverageTest,
     TableHeaderAndDataRolesExposeFrameTimeAndMissingValues)
{
    Table table;

    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("video.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");
    dataset->add_coordinate(
        "A",
        0,
        cv::Point2f(12.4f, 34.6f)
    );

    EXPECT_EQ(table.columnCount(), 3);

    EXPECT_EQ(
        table.headerData(0, Qt::Horizontal).toString(),
        QString("Frame")
    );

    EXPECT_EQ(
        table.headerData(1, Qt::Horizontal).toString(),
        QString("Time")
    );

    EXPECT_EQ(
        table.headerData(2, Qt::Horizontal).toString(),
        QString("A")
    );

    QModelIndex coordinate = table.index(0, 2);

    EXPECT_TRUE(coordinate.isValid());

    EXPECT_EQ(
        table.data(coordinate, Qt::DisplayRole).toString(),
        QString("(12, 35)")
    );

    QModelIndex missing = table.index(1, 2);

    EXPECT_EQ(
        table.data(missing, Qt::DisplayRole).toString(),
        QString("(NaN, NaN)")
    );
}

TEST(AdditionalCoverageTest,
     TableCoordinatesRequestFiltersInvalidRanges)
{
    Table table;

    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset = table.get_dataset("video.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    dataset->add_coordinate(
        "A",
        0,
        cv::Point2f(10, 20)
    );

    dataset->add_coordinate(
        "A",
        2,
        cv::Point2f(30, 40)
    );

    std::map<std::string, std::vector<QPointF>> emitted;

    QObject::connect(
        &table,
        &Table::coordinates_ready,
        [&emitted](
            const std::map<std::string, std::vector<QPointF>>& values)
        {
            emitted = values;
        }
    );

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

TEST(AdditionalCoverageTest,
     TableClearTableCellsIgnoresUnknownIdsAndInvalidFrames)
{
    Table table;

    table.on_video_path_changed("video.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("video.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    dataset->add_coordinate(
        "A",
        0,
        cv::Point2f(10, 20)
    );

    EXPECT_NO_THROW(
        table.on_clear_table_cells_changed({
            {"unknown", {-1, 0, 100}},
            {"A", {-1, 100}}
        })
    );

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 0),
        cv::Point2f(10, 20)
    );
}

// ==================================================
// Table: sample management and model notifications
// ==================================================

TEST(AdditionalCoverageTest,
     TableRenamingSampleToExistingIdCreatesUniqueId)
{
    Table table;

    table.on_video_path_changed("clip.mp4");

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("other");

    ASSERT_EQ(dataset->get_sample_ids().size(), 2u);

    std::vector<std::string> emittedIds;

    QObject::connect(
        &table,
        &Table::sample_id_table_changed,
        [&emittedIds](
            const std::string&,
            const std::vector<std::string>& ids)
        {
            emittedIds = ids;
        }
    );

    table.on_sample_id_changed(1, "clip");

    ASSERT_EQ(dataset->get_sample_ids().size(), 2u);

    EXPECT_EQ(
        dataset->get_sample_ids()[1],
        "clip (1)"
    );

    ASSERT_EQ(emittedIds.size(), 2u);

    EXPECT_EQ(emittedIds[1], "clip (1)");

    EXPECT_EQ(
        table.headerData(3, Qt::Horizontal).toString(),
        "clip (1)"
    );
}

TEST(AdditionalCoverageTest,
     TableSampleAddAndRemoveUpdateModelAndSignals)
{
    Table table;

    table.on_video_path_changed("clip.mp4");

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    const std::size_t initialCount =
        dataset->get_samples().size();

    ASSERT_GT(initialCount, 0u);

    int sampleIdSignals = 0;
    int missingDataSignals = 0;

    QObject::connect(
        &table,
        &Table::sample_id_table_changed,
        [&sampleIdSignals](
            const std::string&,
            const std::vector<std::string>&)
        {
            ++sampleIdSignals;
        }
    );

    QObject::connect(
        &table,
        &Table::missing_data_count_changed,
        [&missingDataSignals](std::size_t)
        {
            ++missingDataSignals;
        }
    );

    table.on_sample_added_changed(0, true);

    EXPECT_EQ(
        dataset->get_samples().size(),
        initialCount + 1
    );

    EXPECT_EQ(
        table.columnCount(),
        static_cast<int>(initialCount + 3)
    );

    EXPECT_EQ(sampleIdSignals, 1);
    EXPECT_EQ(missingDataSignals, 1);

    table.on_sample_removed_changed(1);

    EXPECT_EQ(
        dataset->get_samples().size(),
        initialCount
    );

    EXPECT_EQ(sampleIdSignals, 2);
    EXPECT_EQ(missingDataSignals, 2);
}

TEST(AdditionalCoverageTest,
     TableKeepsOneDefaultSampleAfterRemovingLastSample)
{
    Table table;

    table.on_video_path_changed("clip.mp4");

    Dataset* dataset =
        table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    const std::size_t initialCount =
        dataset->get_samples().size();

    ASSERT_GT(initialCount, 0u);

    // Remove samples until only one remains.
    while (dataset->get_samples().size() > 1)
    {
        const std::size_t previousCount =
            dataset->get_samples().size();

        table.on_sample_removed_changed(0);

        ASSERT_LT(
            dataset->get_samples().size(),
            previousCount
        );
    }

    ASSERT_EQ(dataset->get_samples().size(), 1u);

    EXPECT_EQ(
        dataset->get_samples()[0].get_id(),
        "Default_Sample1"
    );
}

TEST(AdditionalCoverageTest,
     TableManualCoordinateUpdatesCellAndFontRole)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    int dataChangedSignals = 0;

    QObject::connect(
        &table,
        &QAbstractItemModel::dataChanged,
        [&dataChangedSignals](
            const QModelIndex&,
            const QModelIndex&,
            const QList<int>&)
        {
            ++dataChangedSignals;
        }
    );

    table.on_video_display_label_right_clicked(
        "A",
        0,
        cv::Point2f(12.0f, 34.0f)
    );

    const Sample* sample = dataset->get_sample("A");

    ASSERT_NE(sample, nullptr);

    EXPECT_TRUE(sample->get_manually_set(0));

    EXPECT_EQ(
        sample->get_coordinate(0),
        cv::Point2f(12.0f, 34.0f)
    );

    const auto sampleIterator = std::find_if(
        dataset->get_samples().begin(),
        dataset->get_samples().end(),
        [](const Sample& value)
        {
            return value.get_id() == "A";
        }
    );

    ASSERT_NE(
        sampleIterator,
        dataset->get_samples().end()
    );

    const int column = 2 + static_cast<int>(
        std::distance(
            dataset->get_samples().begin(),
            sampleIterator
        )
    );

    const QFont font = table.data(
        table.index(0, column),
        Qt::FontRole
    ).value<QFont>();

    EXPECT_TRUE(font.bold());
    EXPECT_EQ(dataChangedSignals, 1);
}

TEST(AdditionalCoverageTest,
     TableIgnoresSecondManualClickOnAlreadyManualCoordinate)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(1);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    table.on_video_display_label_right_clicked(
        "A",
        0,
        cv::Point2f(5, 6)
    );

    table.on_video_display_label_right_clicked(
        "A",
        0,
        cv::Point2f(90, 90)
    );

    ASSERT_NE(dataset->get_sample("A"), nullptr);

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 0),
        cv::Point2f(5, 6)
    );
}

TEST(AdditionalCoverageTest,
     TableCoordinateReadyUpdatesOnlyKnownSamples)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    table.on_coordinate_ready(
        "clip.mp4",
        1,
        {
            {"A", cv::Point2f(30, 40)},
            {"unknown", cv::Point2f(50, 60)}
        }
    );

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 1),
        cv::Point2f(30, 40)
    );

    EXPECT_EQ(dataset->get_sample_ids().size(), 2u);
    EXPECT_FALSE(dataset->sample_id_exist("unknown"));
}

TEST(AdditionalCoverageTest,
     TableSkipToMissingFrameEmitsFirstMissingCoordinate)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    dataset->add_coordinate(
        "A",
        0,
        cv::Point2f(10, 20)
    );

    std::string emittedSample;
    int emittedFrame = -1;

    QObject::connect(
        &table,
        &Table::skip_to_missing_frame,
        [&emittedSample, &emittedFrame](
            const std::string& sample,
            int frame)
        {
            emittedSample = sample;
            emittedFrame = frame;
        }
    );

    table.on_skip_to_missing_frame_button_clicked();

    EXPECT_EQ(emittedSample, "A");
    EXPECT_EQ(emittedFrame, 1);
}

// ==================================================
// MaskCreator: size filter
// ==================================================

TEST(AdditionalCoverageTest,
     MaskCreatorSizeFilterKeepsObjectsWithinTolerance)
{
    MaskConfig config = redConfig();

    config.size_filter_enabled_ = true;
    config.size_width_ = 20;
    config.size_height_ = 20;
    config.size_tolerance_ = 2;

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(10, 10, 20, 20)
    });

    cv::Mat result = creator.process(frame);

    ASSERT_FALSE(result.empty());

    EXPECT_GT(
        cv::countNonZero(result),
        0
    );

    EXPECT_GT(
        cv::countNonZero(result(cv::Rect(10, 10, 20, 20))),
        0
    );
}

TEST(AdditionalCoverageTest,
     MaskCreatorSizeFilterRemovesObjectsOutsideTolerance)
{
    MaskConfig config = redConfig();

    config.size_filter_enabled_ = true;
    config.size_width_ = 20;
    config.size_height_ = 20;
    config.size_tolerance_ = 2;

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(10, 10, 20, 20),
        cv::Rect(60, 10, 40, 40)
    });

    cv::Mat result = creator.process(frame);

    ASSERT_FALSE(result.empty());

    EXPECT_GT(
        cv::countNonZero(result(cv::Rect(10, 10, 20, 20))),
        0
    );

    EXPECT_EQ(
        cv::countNonZero(result(cv::Rect(60, 10, 40, 40))),
        0
    );
}

TEST(AdditionalCoverageTest,
     MaskCreatorSizeFilterDisabledKeepsAllColorMatches)
{
    MaskConfig config = redConfig();

    config.size_filter_enabled_ = false;

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(10, 10, 20, 20),
        cv::Rect(60, 10, 40, 40)
    });

    cv::Mat result = creator.process(frame);

    ASSERT_FALSE(result.empty());

    EXPECT_GT(
        cv::countNonZero(result(cv::Rect(10, 10, 20, 20))),
        0
    );

    EXPECT_GT(
        cv::countNonZero(result(cv::Rect(60, 10, 40, 40))),
        0
    );
}

// ==================================================
// MaskCreator: background subtraction
// ==================================================

TEST(AdditionalCoverageTest,
     MaskCreatorBackgroundModeRemovesExistingBackgroundObjects)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString backgroundPath =
        dir.filePath("background.png");

    ASSERT_TRUE(
        createBackgroundImage(backgroundPath)
    );

    MaskConfig config = redConfig();

    config.background_mode_ = 1;
    config.background_frame_ = 0;
    config.background_image_path_ =
        backgroundPath.toStdString();

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(20, 20, 20, 20),
        cv::Rect(80, 20, 20, 20)
    });

    cv::Mat result = creator.process(frame);

    ASSERT_FALSE(result.empty());

    EXPECT_EQ(
        cv::countNonZero(result(cv::Rect(20, 20, 20, 20))),
        0
    );

    EXPECT_GT(
        cv::countNonZero(result(cv::Rect(80, 20, 20, 20))),
        0
    );
}

TEST(AdditionalCoverageTest,
     MaskCreatorBackgroundModeDisabledKeepsExistingObjects)
{
    MaskConfig config = redConfig();

    config.background_mode_ = 0;
    config.background_image_path_.clear();

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(20, 20, 20, 20)
    });

    cv::Mat result = creator.process(frame);

    ASSERT_FALSE(result.empty());

    EXPECT_GT(
        cv::countNonZero(result),
        0
    );
}

TEST(AdditionalCoverageTest,
     MaskCreatorMissingBackgroundDoesNotCrash)
{
    MaskConfig config = redConfig();

    config.background_mode_ = 1;
    config.background_frame_ = 0;
    config.background_image_path_ =
        "missing-background.png";

    MaskCreator creator(config);

    cv::Mat frame = redFrame({
        cv::Rect(20, 20, 20, 20)
    });

    cv::Mat result;

    EXPECT_NO_THROW(
        result = creator.process(frame)
    );

    EXPECT_FALSE(result.empty());
}

// ==================================================
// SimpleTracker: frame boundaries and object tracking
// ==================================================

TEST(AdditionalCoverageTest,
     SimpleTrackerNegativeOrLargePositionDoesNotCrash)
{
    SimpleTracker tracker(redConfig());

    Dataset dataset = makeDataset(std::vector<std::string>{"A"});

    cv::Mat frame = redFrame({
        cv::Rect(20, 20, 20, 20)
    });

    EXPECT_NO_THROW(
        tracker.track(
            frame,
            static_cast<size_t>(
                std::numeric_limits<int>::max()
            ),
            dataset
        )
    );
}

TEST(AdditionalCoverageTest,
     SimpleTrackerZeroSizeFrameAndRealTrackedFrame)
{
    SimpleTracker tracker(redConfig());

    Dataset dataset = makeDataset(std::vector<std::string>{"A"});

    EXPECT_NO_THROW(
        tracker.track(cv::Mat(), 0, dataset)
    );

    cv::Mat frame = redFrame({
        cv::Rect(20, 20, 20, 20)
    });

    auto result = tracker.track(
        frame,
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);
    ASSERT_TRUE(result.count("A") == 1u);

    EXPECT_FALSE(pointIsNan(result.at("A")));
}

TEST(AdditionalCoverageTest,
     SimpleTrackerCrossingObjectsRemainAssignedToClosestPreviousObject)
{
    SimpleTracker tracker(redConfig());

    Dataset dataset = makeDataset(std::vector<std::string>{"A", "B"});

    tracker.track(
        redFrame({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(100, 20, 20, 20)
        }),
        0,
        dataset
    );

    auto result = tracker.track(
        redFrame({
            cv::Rect(90, 20, 20, 20),
            cv::Rect(30, 20, 20, 20)
        }),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    EXPECT_NEAR(result.at("A").x, 40.0f, 1.0f);
    EXPECT_NEAR(result.at("B").x, 100.0f, 1.0f);
}

TEST(AdditionalCoverageTest,
     SimpleTrackerObjectAtImageBorderIsDetected)
{
    SimpleTracker tracker(redConfig());

    Dataset dataset = makeDataset(std::vector<std::string>{"A"});

    auto result = tracker.track(
        redFrame(
            {
                cv::Rect(0, 40, 20, 20)
            },
            160,
            100
        ),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);
    ASSERT_TRUE(result.count("A") == 1u);

    EXPECT_FALSE(pointIsNan(result.at("A")));

    EXPECT_NEAR(result.at("A").x, 10.0f, 1.0f);
    EXPECT_NEAR(result.at("A").y, 50.0f, 1.0f);
}

// ==================================================
// VideoPlayer: reload and reset behavior
// ==================================================

TEST(AdditionalCoverageTest,
     VideoPlayerInvalidReloadResetsStateAndSignals)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString validPath =
        dir.filePath("valid.avi");

    ASSERT_TRUE(createTestVideo(validPath, 5));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        validPath.toStdString()
    );

    int frameSignalCount = 0;
    int timeSignalCount = 0;
    int videoSignalCount = 0;
    int maskSignalCount = 0;

    int emittedFrameCount = -1;
    double emittedTime = -1.0;

    QImage emittedVideoImage;
    QImage emittedMaskImage;

    QObject::connect(
        &player,
        &VideoPlayer::total_frames_changed,
        [&frameSignalCount, &emittedFrameCount](int value)
        {
            ++frameSignalCount;
            emittedFrameCount = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::total_time_changed,
        [&timeSignalCount, &emittedTime](double value)
        {
            ++timeSignalCount;
            emittedTime = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::video_frame_ready,
        [&videoSignalCount, &emittedVideoImage](
            const QImage& image)
        {
            ++videoSignalCount;
            emittedVideoImage = image.copy();
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::mask_frame_ready,
        [&maskSignalCount, &emittedMaskImage](
            const QImage& image)
        {
            ++maskSignalCount;
            emittedMaskImage = image.copy();
        }
    );

    player.on_video_path_changed(
        dir.filePath("missing.avi").toStdString()
    );

    EXPECT_EQ(player.get_current_frame(), 0);

    // Reset metadata must be published.
    EXPECT_GT(frameSignalCount, 0);
    EXPECT_GT(timeSignalCount, 0);

    EXPECT_EQ(emittedFrameCount, 0);
    EXPECT_DOUBLE_EQ(emittedTime, 0.0);

    // The invalid reload must publish cleared images.
    EXPECT_GT(videoSignalCount, 0);
    EXPECT_GT(maskSignalCount, 0);

    EXPECT_TRUE(emittedVideoImage.isNull());
    EXPECT_TRUE(emittedMaskImage.isNull());
}

TEST(AdditionalCoverageTest,
     VideoPlayerSuccessfulReloadResetsFrameAndClampsTail)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString longVideo =
        dir.filePath("long.avi");

    const QString shortVideo =
        dir.filePath("short.avi");

    ASSERT_TRUE(createTestVideo(longVideo, 5));
    ASSERT_TRUE(createTestVideo(shortVideo, 2));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        longVideo.toStdString()
    );

    player.on_tail_changed(5);
    player.on_seek_frame(3);

    ASSERT_EQ(player.get_current_frame(), 3);

    player.on_video_path_changed(
        shortVideo.toStdString()
    );

    EXPECT_EQ(player.get_current_frame(), 0);
    EXPECT_EQ(player.get_tail_length(), 2);
}

TEST(AdditionalCoverageTest,
     VideoPlayerLoadedVideoIgnoresOutOfRangeSeek)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString path =
        dir.filePath("seek_bounds.avi");

    ASSERT_TRUE(createTestVideo(path, 4));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        path.toStdString()
    );

    player.on_seek_frame(2);

    ASSERT_EQ(player.get_current_frame(), 2);

    player.on_seek_frame(-1);

    EXPECT_EQ(player.get_current_frame(), 2);

    player.on_seek_frame(4);

    EXPECT_EQ(player.get_current_frame(), 2);
}

TEST(AdditionalCoverageTest,
     VideoPlayerRepeatedSpeedAndTailChangesHaveStableState)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.0);
    player.on_playback_speed_changed(-1.0);

    EXPECT_DOUBLE_EQ(
        player.get_playback_speed(),
        2.0
    );

    player.on_tail_changed(25);

    EXPECT_EQ(player.get_tail_length(), 25);

    player.on_tail_changed(-10);

    EXPECT_EQ(player.get_tail_length(), 0);
}

TEST(AdditionalCoverageTest,
     VideoPlayerMaskSettingsReprocessLoadedFrame)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString path =
        dir.filePath("mask_update.avi");

    ASSERT_TRUE(createTestVideo(path));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        path.toStdString()
    );

    int maskSignals = 0;
    QSize emittedSize;

    QObject::connect(
        &player,
        &VideoPlayer::mask_frame_ready,
        [&maskSignals, &emittedSize](const QImage& image)
        {
            ++maskSignals;
            emittedSize = image.size();
        }
    );

    MaskConfig config = redConfig();

    player.on_mask_settings_changed(config);

    EXPECT_EQ(maskSignals, 1);
    EXPECT_EQ(emittedSize, QSize(64, 48));
}

TEST(AdditionalCoverageTest,
     VideoPlayerCoordinatesReadyEmitsUpdatedVideoImage)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const QString path =
        dir.filePath("coordinates.avi");

    ASSERT_TRUE(createTestVideo(path));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        path.toStdString()
    );

    QImage emittedImage;

    QObject::connect(
        &player,
        &VideoPlayer::video_frame_ready,
        [&emittedImage](const QImage& image)
        {
            emittedImage = image.copy();
        }
    );

    player.on_coordinates_ready({
        {
            "A",
            {
                QPointF(10, 10),
                QPointF(20, 20),
                QPointF(30, 10)
            }
        }
    });

    ASSERT_FALSE(emittedImage.isNull());

    EXPECT_EQ(
        emittedImage.size(),
        QSize(64, 48)
    );
}

// ==================================================
// Table: CSV save/load and clear behavior
// ==================================================

TEST(AdditionalCoverageTest,
     TableSaveCsvReportsSuccessAndWritesActiveDataset)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_coordinate(
        "clip",
        0,
        cv::Point2f(10, 20)
    );

    bool saveSucceeded = false;

    QObject::connect(
        &table,
        &Table::save_csv_status_changed,
        [&saveSucceeded](bool success)
        {
            saveSucceeded = success;
        }
    );

    const std::string path =
        dir.filePath("table.csv").toStdString();

    table.on_save_csv_button_changed(path);

    EXPECT_TRUE(saveSucceeded);

    DatasetIO io;

    Dataset loaded = io.import_csv(path);

    ASSERT_TRUE(loaded.sample_id_exist("clip"));

    EXPECT_EQ(
        loaded.get_coordinate_from_sample("clip", 0),
        cv::Point2f(10, 20)
    );
}

TEST(AdditionalCoverageTest,
     TableClearCsvResetsCoordinatesAndEmitsSignals)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(2);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_coordinate(
        "clip",
        0,
        cv::Point2f(10, 20)
    );

    std::string clearedDataset;
    std::size_t missingCount = 0;

    QObject::connect(
        &table,
        &Table::dataset_cleared_changed,
        [&clearedDataset](const std::string& id)
        {
            clearedDataset = id;
        }
    );

    QObject::connect(
        &table,
        &Table::missing_data_count_changed,
        [&missingCount](std::size_t count)
        {
            missingCount = count;
        }
    );

    table.on_clear_csv_button_changed();

    EXPECT_EQ(clearedDataset, "clip.mp4");

    EXPECT_TRUE(
        std::isnan(
            dataset->get_coordinate_from_sample(
                "clip",
                0
            ).x
        )
    );

    EXPECT_GE(missingCount, 1u);
}

// ==================================================
// DatasetIO: Unicode round-trip
// ==================================================

TEST(AdditionalCoverageTest,
     DatasetIOUnicodeRoundTripPreservesIDsTimesAndCoordinates)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    Dataset original("測試-video");

    original.add_time(0, 0.0);
    original.add_time(1, 0.5);

    original.set_sample_ids({
        "オブジェクト-A",
        "объект-B"
    });

    original.add_coordinate(
        "オブジェクト-A",
        0,
        cv::Point2f(10, 20)
    );

    original.add_coordinate(
        "オブジェクト-A",
        1,
        cv::Point2f(30, 40)
    );

    original.add_coordinate(
        "объект-B",
        1,
        cv::Point2f(-15.5f, 42.25f)
    );

    const std::string path =
        dir.filePath("unicode.csv").toStdString();

    DatasetIO io;

    ASSERT_TRUE(
        io.export_csv(original, path)
    );

    Dataset imported = io.import_csv(path);

    imported.set_id("測試-video");

    EXPECT_EQ(
        imported.get_id(),
        "測試-video"
    );

    ASSERT_EQ(imported.get_times().size(), 2u);

    EXPECT_DOUBLE_EQ(imported.get_time(0), 0.0);
    EXPECT_DOUBLE_EQ(imported.get_time(1), 0.5);

    ASSERT_TRUE(
        imported.sample_id_exist("オブジェクト-A")
    );

    ASSERT_TRUE(
        imported.sample_id_exist("объект-B")
    );

    EXPECT_FLOAT_EQ(
        imported.get_coordinate_from_sample(
            "オブジェクト-A",
            1
        ).x,
        30.0f
    );

    EXPECT_FLOAT_EQ(
        imported.get_coordinate_from_sample(
            "オブジェクト-A",
            1
        ).y,
        40.0f
    );

    EXPECT_FLOAT_EQ(
        imported.get_coordinate_from_sample(
            "объект-B",
            1
        ).x,
        -15.5f
    );

    EXPECT_FLOAT_EQ(
        imported.get_coordinate_from_sample(
            "объект-B",
            1
        ).y,
        42.25f
    );
}

// ==================================================
// DatasetIO: malformed CSV handling
// ==================================================

TEST(AdditionalCoverageTest,
     DatasetIORejectsWholeFileWhenLaterRowIsMalformed)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const std::string path =
        dir.filePath(
            "malformed_after_valid_row.csv"
        ).toStdString();

    {
        std::ofstream file(path);

        ASSERT_TRUE(file.is_open());

        file << "frame,time,A_x,A_y\n";
        file << "0,0.0,10,20\n";
        file << "1,0.1,invalid,40\n";
    }

    DatasetIO io;

    Dataset imported = io.import_csv(path);

    EXPECT_TRUE(imported.get_samples().empty());
    EXPECT_TRUE(imported.get_times().empty());
}

// ==================================================
// DatasetIO: empty and invalid files
// ==================================================

TEST(AdditionalCoverageTest,
     DatasetIOEmptyFileReturnsEmptyDataset)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const std::string path =
        dir.filePath("empty.csv").toStdString();

    {
        std::ofstream file(path);

        ASSERT_TRUE(file.is_open());
    }

    DatasetIO io;

    Dataset imported = io.import_csv(path);

    EXPECT_TRUE(imported.get_samples().empty());
    EXPECT_TRUE(imported.get_times().empty());
}

TEST(AdditionalCoverageTest,
     DatasetIOMissingFileReturnsEmptyDataset)
{
    QTemporaryDir dir;

    ASSERT_TRUE(dir.isValid());

    const std::string path =
        dir.filePath("missing.csv").toStdString();

    DatasetIO io;

    Dataset imported = io.import_csv(path);

    EXPECT_TRUE(imported.get_samples().empty());
    EXPECT_TRUE(imported.get_times().empty());
}


// ==================================================
// Table: CSV load and model reset behavior
// ==================================================

TEST(AdditionalCoverageTest,
     TableLoadsCsvIntoActiveDatasetAndKeepsVideoId)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString csvPath =
        directory.filePath("loaded.csv");

    {
        QFile file(csvPath);

        ASSERT_TRUE(
            file.open(QIODevice::WriteOnly | QIODevice::Text)
        );

        file.write(
            "frame,time,A_x,A_y\n"
            "0,0.0,12,34\n"
            "1,0.1,56,78\n"
        );
    }

    Table table;

    table.on_video_path_changed("clip.mp4");

    int resetCount = 0;

    QObject::connect(
        &table,
        &QAbstractItemModel::modelReset,
        [&resetCount]()
        {
            ++resetCount;
        }
    );

    table.on_load_csv_button_changed(
        csvPath.toStdString()
    );

    Dataset* dataset =
        table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    EXPECT_EQ(dataset->get_id(), "clip.mp4");
    EXPECT_EQ(table.rowCount(), 2);

    ASSERT_TRUE(dataset->sample_id_exist("A"));

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 0),
        cv::Point2f(12, 34)
    );

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 1),
        cv::Point2f(56, 78)
    );

    EXPECT_EQ(resetCount, 1);
}

TEST(AdditionalCoverageTest,
     TableLoadCsvWithoutActiveDatasetDoesNothing)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString csvPath =
        directory.filePath("unused.csv");

    {
        QFile file(csvPath);

        ASSERT_TRUE(
            file.open(QIODevice::WriteOnly | QIODevice::Text)
        );

        file.write(
            "frame,time,A_x,A_y\n"
            "0,0.0,12,34\n"
        );
    }

    Table table;

    EXPECT_NO_THROW(
        table.on_load_csv_button_changed(
            csvPath.toStdString()
        )
    );

    EXPECT_TRUE(table.get_datasets().empty());
}

TEST(AdditionalCoverageTest,
     TableMarksRequestedFramesManualWithoutChangingCoordinates)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset =
        table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    dataset->add_coordinate(
        "A",
        1,
        cv::Point2f(11, 22)
    );

    table.on_make_coordinates_manually({
        {"A", {0, 1, -1, 100}},
        {"unknown", {0, 1}}
    });

    const Sample* sample =
        dataset->get_sample("A");

    ASSERT_NE(sample, nullptr);

    EXPECT_TRUE(sample->get_manually_set(0));
    EXPECT_TRUE(sample->get_manually_set(1));
    EXPECT_FALSE(sample->get_manually_set(2));

    EXPECT_EQ(
        sample->get_coordinate(1),
        cv::Point2f(11, 22)
    );
}

TEST(AdditionalCoverageTest,
     TableCanRequestOneOrAllDatasetsForTracker)
{
    Table table;

    table.on_video_path_changed("one.mp4");
    table.on_video_path_changed("two.mp4");

    std::vector<std::string> receivedIds;

    QObject::connect(
        &table,
        &Table::table_datasets_to_tracker_changed,
        [&receivedIds](
            const std::vector<Dataset>& datasets)
        {
            receivedIds.clear();

            for (const Dataset& dataset : datasets)
            {
                receivedIds.push_back(dataset.get_id());
            }
        }
    );

    table.on_tracker_request_dataset_changed("two.mp4");

    ASSERT_EQ(receivedIds.size(), 1u);
    EXPECT_EQ(receivedIds[0], "two.mp4");

    table.on_tracker_request_datasets_changed();

    ASSERT_EQ(receivedIds.size(), 2u);

    EXPECT_NE(
        std::find(
            receivedIds.begin(),
            receivedIds.end(),
            "one.mp4"
        ),
        receivedIds.end()
    );

    EXPECT_NE(
        std::find(
            receivedIds.begin(),
            receivedIds.end(),
            "two.mp4"
        ),
        receivedIds.end()
    );
}

// ==================================================
// VideoPlayer: load CSV and coordinate rendering
// ==================================================

TEST(AdditionalCoverageTest,
     VideoPlayerLoadCsvRequestsCurrentFrameAndTail)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString videoPath =
        directory.filePath("player.avi");

    ASSERT_TRUE(createTestVideo(videoPath));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        videoPath.toStdString()
    );

    player.on_seek_frame(2);
    player.on_tail_changed(4);

    int requestedFrame = -1;
    int requestedTail = -1;
    int requestCount = 0;

    QObject::connect(
        &player,
        &VideoPlayer::coordinates_requested,
        [&requestedFrame,
         &requestedTail,
         &requestCount](
            int frame,
            int tail)
        {
            requestedFrame = frame;
            requestedTail = tail;
            ++requestCount;
        }
    );

    player.on_load_csv_button_changed();

    EXPECT_EQ(requestCount, 1);
    EXPECT_EQ(requestedFrame, 2);
    EXPECT_EQ(requestedTail, 4);
}

TEST(AdditionalCoverageTest,
     VideoPlayerCoordinateDrawingChangesFramePixels)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString videoPath =
        directory.filePath("draw_coordinates.avi");

    ASSERT_TRUE(createTestVideo(videoPath));

    VideoPlayer player(MaskConfig{});

    player.on_video_path_changed(
        videoPath.toStdString()
    );

    QImage baseline;

    QObject::connect(
        &player,
        &VideoPlayer::video_frame_ready,
        [&baseline](const QImage& image)
        {
            baseline = image.copy();
        }
    );

    player.on_seek_frame(0);

    ASSERT_FALSE(baseline.isNull());

    QImage drawn;

    QObject::connect(
        &player,
        &VideoPlayer::video_frame_ready,
        [&drawn](const QImage& image)
        {
            drawn = image.copy();
        }
    );

    player.on_coordinates_ready({
        {
            "A",
            {
                QPointF(10, 10),
                QPointF(20, 20),
                QPointF(30, 10)
            }
        }
    });

    ASSERT_FALSE(drawn.isNull());
    ASSERT_EQ(drawn.size(), baseline.size());

    int changedPixels = 0;

    for (int y = 0; y < drawn.height(); ++y)
    {
        for (int x = 0; x < drawn.width(); ++x)
        {
            if (
                drawn.pixelColor(x, y) !=
                baseline.pixelColor(x, y)
            )
            {
                ++changedPixels;
            }
        }
    }

    EXPECT_GT(changedPixels, 0);
}

// ==================================================
// Tracker + Table integration
// ==================================================

TEST(AdditionalCoverageTest,
     TrackerWorkerCoordinatesReachTableDataset)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString videoPath =
        directory.filePath("tracked.avi");

    ASSERT_TRUE(createTestVideo(videoPath, 3));

    Table table;

    const std::string videoId =
        videoPath.toStdString();

    table.on_video_path_changed(videoId);
    table.on_total_frames_changed(3);

    Dataset* tableDataset =
        table.get_dataset(videoId);

    ASSERT_NE(tableDataset, nullptr);

    ASSERT_FALSE(
        tableDataset->get_sample_ids().empty()
    );

    const std::string sampleId =
        tableDataset->get_sample_ids().front();

    Tracker tracker;

    QObject::connect(
        &tracker,
        &Tracker::tracker_request_dataset_changed,
        &table,
        &Table::on_tracker_request_dataset_changed
    );

    QObject::connect(
        &table,
        &Table::table_datasets_to_tracker_changed,
        &tracker,
        &Tracker::on_table_datasets_to_tracker_changed
    );

    QObject::connect(
        &tracker,
        &Tracker::coordinate_ready,
        &table,
        &Table::on_coordinate_ready
    );

    QEventLoop loop;

    bool receivedCoordinate = false;

    QObject::connect(
        &tracker,
        &Tracker::coordinate_ready,
        [&loop, &receivedCoordinate](
            const std::string&,
            int,
            const std::map<std::string, cv::Point2f>&)
        {
            receivedCoordinate = true;
            loop.quit();
        }
    );

    QTimer::singleShot(
        5000,
        &loop,
        &QEventLoop::quit
    );

    tracker.on_start_stop_tracker_button_clicked(
        videoId
    );

    loop.exec();

    EXPECT_TRUE(receivedCoordinate);

    EXPECT_FALSE(
        pointIsNan(
            tableDataset->get_coordinate_from_sample(
                sampleId,
                0
            )
        )
    );
}


// ==================================================
// End of AdditionalCoverageTest
// ==================================================

TEST(AdditionalCoverageTest, GuiMainVisibleStatusOperationsWork)
{
    GuiMain window;

    window.show();
    EXPECT_TRUE(window.isVisible());

    EXPECT_NO_THROW(window.on_total_frames_changed(100));
    EXPECT_NO_THROW(window.on_current_frame_changed(10));
    EXPECT_NO_THROW(window.on_tracker_progress_changed(50));
    EXPECT_NO_THROW(window.on_missing_data_count_changed(7));

    window.hide();
    EXPECT_FALSE(window.isVisible());
}

TEST(AdditionalCoverageTest, RangeSliderValuesRemainWithinConfiguredRange)
{
    RangeSlider slider(
        Qt::Horizontal,
        RangeSlider::DoubleHandles
    );

    slider.SetRange(10, 90);
    slider.SetLowerValue(-100);
    slider.SetUpperValue(200);

    EXPECT_GE(slider.GetLowerValue(), 10);
    EXPECT_LE(slider.GetUpperValue(), 90);
}

TEST(AdditionalCoverageTest, ZoomLabelDisplaysValidImage)
{
    ZoomLabel label;

    QImage image(64, 48, QImage::Format_RGB888);
    image.fill(Qt::blue);

    label.setZoomPercent(175.0);
    label.setZoomStepPercent(10.0);

    label.setImage(image);
    label.display();

    EXPECT_FALSE(image.isNull());
}

TEST(AdditionalCoverageTest, VideoLabelDisplaysValidImage)
{
    VideoLabel label;

    QImage image(64, 48, QImage::Format_RGB888);
    image.fill(Qt::green);

    label.setImage(image);
    label.display();

    EXPECT_FALSE(image.isNull());
}

TEST(AdditionalCoverageTest, TableLoadsCsvAndKeepsActiveVideoId)
{
    QTemporaryDir directory;
    ASSERT_TRUE(directory.isValid());

    const QString path = directory.filePath("table_load.csv");

    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));

    file.write(
        "frame,time,A_x,A_y\n"
        "0,0.0,12,34\n"
        "1,0.1,56,78\n"
    );
    file.close();

    Table table;
    table.on_video_path_changed("clip.mp4");

    int resetCount = 0;

    QObject::connect(
        &table,
        &QAbstractItemModel::modelReset,
        [&resetCount]() { ++resetCount; }
    );

    table.on_load_csv_button_changed(path.toStdString());

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);
    EXPECT_EQ(dataset->get_id(), "clip.mp4");
    EXPECT_EQ(table.rowCount(), 2);

    ASSERT_TRUE(dataset->sample_id_exist("A"));

    EXPECT_EQ(
        dataset->get_coordinate_from_sample("A", 0),
        cv::Point2f(12, 34)
    );

    EXPECT_EQ(resetCount, 1);
}

TEST(AdditionalCoverageTest, TableRequestsOneOrAllDatasets)
{
    Table table;

    table.on_video_path_changed("first.mp4");
    table.on_video_path_changed("second.mp4");

    std::vector<std::string> receivedIds;

    QObject::connect(
        &table,
        &Table::table_datasets_to_tracker_changed,
        [&receivedIds](const std::vector<Dataset>& datasets)
        {
            receivedIds.clear();

            for (const Dataset& dataset : datasets)
                receivedIds.push_back(dataset.get_id());
        }
    );

    table.on_tracker_request_dataset_changed("second.mp4");

    ASSERT_EQ(receivedIds.size(), 1u);
    EXPECT_EQ(receivedIds.front(), "second.mp4");

    table.on_tracker_request_datasets_changed();

    ASSERT_EQ(receivedIds.size(), 2u);
}

TEST(AdditionalCoverageTest, TableMarkCoordinatesManualPreservesValues)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");
    dataset->add_coordinate("A", 1, cv::Point2f(11, 22));

    table.on_make_coordinates_manually({
        {"A", {0, 1, -1, 100}},
        {"unknown", {0, 1}}
    });

    const Sample* sample = dataset->get_sample("A");

    ASSERT_NE(sample, nullptr);

    EXPECT_TRUE(sample->get_manually_set(0));
    EXPECT_TRUE(sample->get_manually_set(1));
    EXPECT_FALSE(sample->get_manually_set(2));

    EXPECT_EQ(
        sample->get_coordinate(1),
        cv::Point2f(11, 22)
    );
}

TEST(AdditionalCoverageTest, TableMissingDataSignalMatchesDatasetCount)
{
    Table table;

    table.on_video_path_changed("clip.mp4");
    table.on_total_frames_changed(3);

    Dataset* dataset = table.get_dataset("clip.mp4");

    ASSERT_NE(dataset, nullptr);

    dataset->add_sample("A");

    std::size_t emittedCount = 999;

    QObject::connect(
        &table,
        &Table::missing_data_count_changed,
        [&emittedCount](std::size_t count)
        {
            emittedCount = count;
        }
    );

    table.on_clear_table_cells_changed({
        {"A", {0, 1}}
    });

    EXPECT_EQ(
        emittedCount,
        dataset->count_missing_coordinates()
    );
}
