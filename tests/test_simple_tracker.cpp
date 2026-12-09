
#include <gtest/gtest.h>

#include "quappo/tracker/simple_tracker.hpp"

#include <opencv2/opencv.hpp>

#include <cmath>
#include <limits>
#include <map>
#include <string>
#include <vector>

namespace
{
    constexpr int FRAME_WIDTH = 160;
    constexpr int FRAME_HEIGHT = 100;

    const float NAN_VALUE =
        std::numeric_limits<float>::quiet_NaN();

    Dataset make_dataset(const std::vector<std::string>& ids)
    {
        Dataset dataset;

        for (const auto& id : ids)
        {
            dataset.add_sample(id);
        }

        return dataset;
    }

    MaskConfig red_config()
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

    cv::Mat empty_frame(
        int width = FRAME_WIDTH,
        int height = FRAME_HEIGHT)
    {
        return cv::Mat(
            height,
            width,
            CV_8UC3,
            cv::Scalar(0, 0, 0)
        );
    }

    cv::Mat frame_with_objects(
        const std::vector<cv::Rect>& rectangles)
    {
        cv::Mat frame = empty_frame();

        for (const auto& rectangle : rectangles)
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

    cv::Mat red_square(int x, int y = 20, int size = 20)
    {
        return frame_with_objects({
            cv::Rect(x, y, size, size)
        });
    }

    bool is_nan_point(const cv::Point2f& point)
    {
        return std::isnan(point.x) || std::isnan(point.y);
    }

    void expect_point_near(
        const cv::Point2f& actual,
        float x,
        float y,
        float tolerance = 1.0f)
    {
        EXPECT_FALSE(is_nan_point(actual));
        EXPECT_NEAR(actual.x, x, tolerance);
        EXPECT_NEAR(actual.y, y, tolerance);
    }
}

// ============================================================
// Construction and initial state
// ============================================================

TEST(SimpleTrackerTest, DefaultConstructor)
{
    SimpleTracker tracker;

    EXPECT_NO_THROW(
        tracker.set_first_frame(true)
    );
}

TEST(SimpleTrackerTest, ConstructorWithMaskConfig)
{
    MaskConfig config = red_config();

    EXPECT_NO_THROW(
        SimpleTracker tracker(config)
    );
}

TEST(SimpleTrackerTest, EmptyDatasetReturnsEmptyResult)
{
    SimpleTracker tracker(red_config());
    Dataset dataset;

    auto result = tracker.track(
        red_square(20),
        0,
        dataset
    );

    EXPECT_TRUE(result.empty());
}


TEST(SimpleTrackerTest, EmptyFrameWithNoSamplesReturnsEmptyResult)
{
    SimpleTracker tracker(red_config());
    Dataset dataset;

    cv::Mat empty;

    EXPECT_NO_THROW(
        {
            auto result = tracker.track(empty, 0, dataset);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(SimpleTrackerTest, EmptyFrameWithSamplesDoesNotCrash)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    cv::Mat empty;

    EXPECT_NO_THROW(
        {
            auto result = tracker.track(empty, 0, dataset);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(SimpleTrackerTest, EmptyFrameAfterValidFrameDoesNotCrash)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    auto first = tracker.track(
        red_square(20),
        0,
        dataset
    );

    ASSERT_EQ(first.size(), 1u);
    ASSERT_FALSE(is_nan_point(first.at("A")));

    cv::Mat empty;

    EXPECT_NO_THROW(
        {
            auto result = tracker.track(empty, 1, dataset);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(SimpleTrackerTest, TrackingCanContinueAfterEmptyFrame)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    tracker.track(red_square(20), 0, dataset);

    EXPECT_NO_THROW(
        tracker.track(cv::Mat(), 1, dataset)
    );

    auto result = tracker.track(
        red_square(40),
        2,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);
    expect_point_near(result.at("A"), 50, 30);
}


// ============================================================
// Initial object detection
// ============================================================

TEST(SimpleTrackerTest, TracksSingleObject)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    auto result = tracker.track(
        red_square(20),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    expect_point_near(
        result.at("A"),
        30.0f,
        30.0f
    );
}

TEST(SimpleTrackerTest, TracksObjectsFromLeftToRight)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(60, 20, 20, 20)
        }),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    expect_point_near(result.at("A"), 30, 30);
    expect_point_near(result.at("B"), 70, 30);
}

TEST(SimpleTrackerTest, InitialDetectionSelectsLargestObjects)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(5, 10, 10, 10),
            cv::Rect(40, 10, 30, 30),
            cv::Rect(100, 10, 20, 20)
        }),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    // The two largest objects should be selected.
    // Assignment should then be left to right.
    expect_point_near(result.at("A"), 55, 25);
    expect_point_near(result.at("B"), 110, 20);
}

TEST(SimpleTrackerTest, MoreObjectsThanSamplesAreIgnored)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(10, 20, 20, 20),
            cv::Rect(60, 20, 30, 30),
            cv::Rect(120, 20, 10, 10)
        }),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    // Only the largest object should be selected.
    expect_point_near(result.at("A"), 75, 35);
}

TEST(SimpleTrackerTest, FewerObjectsThanSamplesProducesNaN)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B", "C"});

    auto result = tracker.track(
        red_square(20),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 3u);

    EXPECT_FALSE(is_nan_point(result.at("A")));
    EXPECT_TRUE(is_nan_point(result.at("B")));
    EXPECT_TRUE(is_nan_point(result.at("C")));
}

TEST(SimpleTrackerTest, NoDetectedObjectsProducesNaN)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    auto result = tracker.track(
        empty_frame(),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    EXPECT_TRUE(is_nan_point(result.at("A")));
    EXPECT_TRUE(is_nan_point(result.at("B")));
}

// ============================================================
// Object tracking over multiple frames
// ============================================================

TEST(SimpleTrackerTest, TracksMovingObject)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    tracker.track(red_square(20), 0, dataset);

    auto result = tracker.track(
        red_square(40),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    expect_point_near(result.at("A"), 50, 30);
}

TEST(SimpleTrackerTest, TracksMultipleMovingObjects)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    tracker.track(
        frame_with_objects({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(100, 20, 20, 20)
        }),
        0,
        dataset
    );

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(30, 20, 20, 20),
            cv::Rect(90, 20, 20, 20)
        }),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    expect_point_near(result.at("A"), 40, 30);
    expect_point_near(result.at("B"), 100, 30);
}

TEST(SimpleTrackerTest, TracksObjectAfterTemporaryDisappearance)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    tracker.track(red_square(20), 0, dataset);

    auto missing = tracker.track(
        empty_frame(),
        1,
        dataset
    );

    ASSERT_EQ(missing.size(), 1u);
    EXPECT_TRUE(is_nan_point(missing.at("A")));

    auto recovered = tracker.track(
        red_square(40),
        2,
        dataset
    );

    ASSERT_EQ(recovered.size(), 1u);

    expect_point_near(recovered.at("A"), 50, 30);
}

TEST(SimpleTrackerTest, LastKnownPositionIsPreservedWhenObjectDisappears)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    tracker.track(red_square(20), 0, dataset);

    tracker.track(
        empty_frame(),
        1,
        dataset
    );

    auto result = tracker.track(
        red_square(25),
        2,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    expect_point_near(result.at("A"), 35, 30);
}

TEST(SimpleTrackerTest, OneMissingObjectDoesNotInvalidateOtherObjects)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    tracker.track(
        frame_with_objects({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(100, 20, 20, 20)
        }),
        0,
        dataset
    );

    auto result = tracker.track(
        red_square(105),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    EXPECT_TRUE(is_nan_point(result.at("A")));
    expect_point_near(result.at("B"), 115, 30);
}

TEST(SimpleTrackerTest, ObjectsAreAssignedToDifferentPreviousPositions)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    tracker.track(
        frame_with_objects({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(40, 20, 20, 20)
        }),
        0,
        dataset
    );

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(25, 20, 20, 20),
            cv::Rect(35, 20, 20, 20)
        }),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    EXPECT_NE(
        result.at("A").x,
        result.at("B").x
    );
}

// ============================================================
// Manual coordinates
// ============================================================

TEST(SimpleTrackerTest, PreservesManualCoordinate)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    dataset.add_coordinate(
        "A",
        0,
        cv::Point2f(12, 34),
        true
    );

    auto result = tracker.track(
        red_square(20),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    EXPECT_FLOAT_EQ(result.at("A").x, 12);
    EXPECT_FLOAT_EQ(result.at("A").y, 34);
}

TEST(SimpleTrackerTest, ManualCoordinateIsPreservedWithoutDetectedObject)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    dataset.add_coordinate(
        "A",
        0,
        cv::Point2f(50, 60),
        true
    );

    auto result = tracker.track(
        empty_frame(),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    EXPECT_FLOAT_EQ(result.at("A").x, 50);
    EXPECT_FLOAT_EQ(result.at("A").y, 60);
}

TEST(SimpleTrackerTest, ManualCoordinateUpdatesLastKnownPosition)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    tracker.track(red_square(20), 0, dataset);

    dataset.add_coordinate(
        "A",
        1,
        cv::Point2f(80, 60),
        true
    );

    auto manual_result = tracker.track(
        red_square(20),
        1,
        dataset
    );

    expect_point_near(
        manual_result.at("A"),
        80,
        60
    );

    auto next_result = tracker.track(
        red_square(75),
        2,
        dataset
    );

    ASSERT_EQ(next_result.size(), 1u);

    expect_point_near(
        next_result.at("A"),
        85,
        30
    );
}

TEST(SimpleTrackerTest, NonManualCoordinateCanBeReplacedByTracking)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    dataset.add_coordinate(
        "A",
        0,
        cv::Point2f(10, 10),
        false
    );

    auto result = tracker.track(
        red_square(40),
        0,
        dataset
    );

    ASSERT_EQ(result.size(), 1u);

    expect_point_near(result.at("A"), 50, 30);
}

// ============================================================
// Frame and dataset edge cases
// ============================================================

TEST(SimpleTrackerTest, DifferentFrameSizesAreSupported)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    cv::Mat first = empty_frame(100, 100);

    cv::rectangle(
        first,
        cv::Rect(20, 20, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    tracker.track(first, 0, dataset);

    cv::Mat second = empty_frame(200, 150);

    cv::rectangle(
        second,
        cv::Rect(40, 20, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    auto result = tracker.track(second, 1, dataset);

    ASSERT_EQ(result.size(), 1u);

    expect_point_near(result.at("A"), 50, 30);
}

TEST(SimpleTrackerTest, NegativeFrameIndexDoesNotCrash)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    EXPECT_NO_THROW(
        tracker.track(red_square(20), 0, dataset)
    );
}

TEST(SimpleTrackerTest, RepeatedTrackingAtSameFrameDoesNotCrash)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    EXPECT_NO_THROW(
        tracker.track(red_square(20), 0, dataset)
    );

    EXPECT_NO_THROW(
        tracker.track(red_square(30), 0, dataset)
    );

    EXPECT_NO_THROW(
        tracker.track(red_square(40), 0, dataset)
    );
}

// ============================================================
// Configuration
// ============================================================

TEST(SimpleTrackerTest, SetConfigChangesDetection)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A"});

    auto first = tracker.track(
        red_square(20),
        0,
        dataset
    );

    ASSERT_EQ(first.size(), 1u);
    EXPECT_FALSE(is_nan_point(first.at("A")));

    MaskConfig blue_config;

    blue_config.hue_min_ = 100;
    blue_config.hue_max_ = 130;
    blue_config.saturation_min_ = 100;
    blue_config.saturation_max_ = 255;
    blue_config.value_min_ = 100;
    blue_config.value_max_ = 255;

    tracker.set_config(blue_config);

    auto second = tracker.track(
        red_square(20),
        1,
        dataset
    );

    ASSERT_EQ(second.size(), 1u);
    EXPECT_TRUE(is_nan_point(second.at("A")));
}

TEST(SimpleTrackerTest, OpeningFilterRemovesSmallNoise)
{
    MaskConfig config = red_config();

    config.opening_enabled_ = true;
    config.opening_size_ = 3;

    SimpleTracker tracker(config);
    Dataset dataset = make_dataset({"A"});

    cv::Mat frame = empty_frame();

    cv::rectangle(
        frame,
        cv::Rect(30, 30, 1, 1),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    auto result = tracker.track(frame, 0, dataset);

    ASSERT_EQ(result.size(), 1u);
    EXPECT_TRUE(is_nan_point(result.at("A")));
}

TEST(SimpleTrackerTest, ResetFirstFrameUsesInitialDetectionAgain)
{
    SimpleTracker tracker(red_config());
    Dataset dataset = make_dataset({"A", "B"});

    tracker.track(
        frame_with_objects({
            cv::Rect(20, 20, 20, 20),
            cv::Rect(100, 20, 20, 20)
        }),
        0,
        dataset
    );

    tracker.set_first_frame(true);

    auto result = tracker.track(
        frame_with_objects({
            cv::Rect(40, 20, 20, 20),
            cv::Rect(80, 20, 20, 20)
        }),
        1,
        dataset
    );

    ASSERT_EQ(result.size(), 2u);

    expect_point_near(result.at("A"), 50, 30);
    expect_point_near(result.at("B"), 90, 30);
}
