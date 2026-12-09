#include <gtest/gtest.h>

#include "quappo/mask/mask_creator.hpp"

TEST(MaskCreatorTest, DefaultConfigIsReturnedWithoutChangingFrame)
{
    MaskConfig config;
    MaskCreator creator(config);

    cv::Mat frame(16, 16, CV_8UC3, cv::Scalar(20, 40, 60));
    cv::Mat result = creator.process(frame);

    EXPECT_EQ(result.rows, frame.rows);
    EXPECT_EQ(result.cols, frame.cols);
    EXPECT_EQ(result.type(), CV_8UC1);
}

TEST(MaskCreatorTest, SetAndGetConfig)
{
    MaskCreator creator(MaskConfig{});
    MaskConfig config;
    config.hue_min_ = 10;
    config.hue_max_ = 20;

    creator.set_config(config);

    EXPECT_EQ(creator.get_config().hue_min_, 10);
    EXPECT_EQ(creator.get_config().hue_max_, 20);
}


TEST(MaskCreatorTest, CreatesBinaryMaskForMatchingRedPixels)
{
    MaskConfig config;
    config.hue_min_ = 0;
    config.hue_max_ = 10;
    config.saturation_min_ = 100;
    config.saturation_max_ = 255;
    config.value_min_ = 100;
    config.value_max_ = 255;

    MaskCreator creator(config);

    // Black background
    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));

    // Red rectangle in the center
    cv::rectangle(
        frame,
        cv::Rect(5, 5, 10, 10),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 100);

    double min_value = 0.0;
    double max_value = 0.0;

    cv::minMaxLoc(result, &min_value, &max_value);

    EXPECT_EQ(min_value, 0.0);
    EXPECT_EQ(max_value, 255.0);
}

