#include <gtest/gtest.h>

#include "quappo/tracker/simple_tracker.hpp"

namespace {

Dataset make_dataset(const std::vector<std::string>& ids)
{
    Dataset dataset;
    for (const std::string& id : ids)
        dataset.add_sample(id);
    return dataset;
}

cv::Mat red_square()
{
    cv::Mat frame(100, 100, CV_8UC3, cv::Scalar(0, 0, 0));
    cv::rectangle(frame, cv::Rect(20, 20, 20, 20), cv::Scalar(0, 0, 255), cv::FILLED);
    cv::rectangle(frame, cv::Rect(60, 20, 20, 20), cv::Scalar(0, 0, 255), cv::FILLED);
    return frame;
}

} // namespace

TEST(SimpleTrackerTest, TracksObjectsFromLeftToRight)
{
    MaskConfig config;
    config.hue_min_ = 0;
    config.hue_max_ = 10;
    config.saturation_min_ = 100;
    config.saturation_max_ = 255;
    config.value_min_ = 100;
    config.value_max_ = 255;

    SimpleTracker tracker(config);
    Dataset dataset = make_dataset({"A", "B"});

    const std::map<std::string, cv::Point2f> result = tracker.track(red_square(), 0, dataset);

    ASSERT_EQ(result.size(), 2u);
    EXPECT_NEAR(result.at("A").x, 30.0f, 1.0f);
    EXPECT_NEAR(result.at("A").y, 30.0f, 1.0f);
    EXPECT_NEAR(result.at("B").x, 70.0f, 1.0f);
    EXPECT_NEAR(result.at("B").y, 30.0f, 1.0f);
}

TEST(SimpleTrackerTest, PreservesManualCoordinate)
{
    SimpleTracker tracker;
    Dataset dataset = make_dataset({"A"});
    dataset.add_coordinate("A", 0, cv::Point2f(12.0f, 34.0f), true);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));
    const std::map<std::string, cv::Point2f> result = tracker.track(frame, 0, dataset);

    ASSERT_EQ(result.size(), 1u);
    EXPECT_FLOAT_EQ(result.at("A").x, 12.0f);
    EXPECT_FLOAT_EQ(result.at("A").y, 34.0f);
}

TEST(SimpleTrackerTest, SetConfigAndResetFirstFrame)
{
    SimpleTracker tracker;
    MaskConfig config;
    config.opening_enabled_ = true;

    tracker.set_config(config);
    tracker.set_first_frame(true);

    SUCCEED();
}
