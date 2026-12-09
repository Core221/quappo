
#include <gtest/gtest.h>

#include "quappo/mask/mask_creator.hpp"

namespace
{

MaskConfig createRedMaskConfig()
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

cv::Mat createRedFrame(int width = 20, int height = 20)
{
    return cv::Mat(
        height,
        width,
        CV_8UC3,
        cv::Scalar(0, 0, 255)
    );
}

} // namespace


// ==================================================
// Construction and configuration
// ==================================================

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
    config.saturation_min_ = 50;
    config.value_min_ = 80;

    creator.set_config(config);

    EXPECT_EQ(creator.get_config().hue_min_, 10);
    EXPECT_EQ(creator.get_config().hue_max_, 20);
    EXPECT_EQ(creator.get_config().saturation_min_, 50);
    EXPECT_EQ(creator.get_config().value_min_, 80);
}

TEST(MaskCreatorTest, UpdatedConfigAffectsProcessing)
{
    MaskCreator creator(MaskConfig{});

    MaskConfig config = createRedMaskConfig();
    creator.set_config(config);

    cv::Mat frame = createRedFrame();

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 400);
}


// ==================================================
// HSV filtering
// ==================================================

TEST(MaskCreatorTest, CreatesBinaryMaskForMatchingRedPixels)
{
    MaskConfig config = createRedMaskConfig();
    MaskCreator creator(config);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));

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

TEST(MaskCreatorTest, BlackImageProducesEmptyMask)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, WhiteImageProducesEmptyMask)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(255, 255, 255));

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, PixelsOutsideHueRangeAreRejected)
{
    MaskCreator creator(createRedMaskConfig());

    // Blue has a hue far outside the configured red range.
    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(255, 0, 0));

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, PixelsBelowSaturationThresholdAreRejected)
{
    MaskConfig config = createRedMaskConfig();
    config.saturation_min_ = 200;

    MaskCreator creator(config);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(50, 50, 60));

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, PixelsBelowValueThresholdAreRejected)
{
    MaskConfig config = createRedMaskConfig();
    config.value_min_ = 150;

    MaskCreator creator(config);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 100));

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}


// ==================================================
// Output properties
// ==================================================

TEST(MaskCreatorTest, OutputIsAlwaysSingleChannel)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame = createRedFrame();

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(result.channels(), 1);
    EXPECT_EQ(result.depth(), CV_8U);
}

TEST(MaskCreatorTest, ProcessDoesNotModifyOriginalFrame)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame = createRedFrame();
    cv::Mat original = frame.clone();

    creator.process(frame);

    EXPECT_EQ(cv::norm(frame, original, cv::NORM_INF), 0.0);
}

TEST(MaskCreatorTest, OutputContainsOnlyZeroAnd255)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(30, 30, CV_8UC3, cv::Scalar(0, 0, 0));

    cv::rectangle(
        frame,
        cv::Rect(5, 5, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    cv::Mat result = creator.process(frame);

    cv::Mat invalid_pixels;

    cv::Mat zero_mask;
    cv::Mat white_mask;

    cv::compare(result, 0, zero_mask, cv::CMP_EQ);
    cv::compare(result, 255, white_mask, cv::CMP_EQ);

    cv::bitwise_or(zero_mask, white_mask, invalid_pixels);

    EXPECT_EQ(cv::countNonZero(invalid_pixels), result.total());
}


// ==================================================
// Median filter
// ==================================================

TEST(MaskCreatorTest, MedianFilterRemovesSmallNoise)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.median_filter_size_ = 3;

    MaskCreator creator(config);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));

    // One isolated red pixel.
    frame.at<cv::Vec3b>(10, 10) = cv::Vec3b(0, 0, 255);

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, MedianFilterProducesCorrectDimensions)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame(40, 30);

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(result.rows, 30);
    EXPECT_EQ(result.cols, 40);
    EXPECT_EQ(result.type(), CV_8UC1);
}


// ==================================================
// Gaussian filter
// ==================================================

TEST(MaskCreatorTest, GaussianFilterProducesBinaryOutput)
{
    MaskConfig config = createRedMaskConfig();

    config.gaussian_filter_enabled_ = true;
    config.gaussian_filter_size_ = 3;

    MaskCreator creator(config);

    cv::Mat frame(40, 40, CV_8UC3, cv::Scalar(0, 0, 0));

    cv::rectangle(
        frame,
        cv::Rect(10, 10, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(result.type(), CV_8UC1);

    double min_value = 0.0;
    double max_value = 0.0;

    cv::minMaxLoc(result, &min_value, &max_value);

    EXPECT_EQ(min_value, 0.0);
    EXPECT_EQ(max_value, 255.0);
}


// ==================================================
// Morphological operations
// ==================================================

TEST(MaskCreatorTest, OpeningRemovesSmallObjects)
{
    MaskConfig config = createRedMaskConfig();

    config.opening_enabled_ = true;
    config.opening_size_ = 3;

    MaskCreator creator(config);

    cv::Mat frame(20, 20, CV_8UC3, cv::Scalar(0, 0, 0));

    // Single pixel should be removed by opening.
    frame.at<cv::Vec3b>(10, 10) = cv::Vec3b(0, 0, 255);

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 0);
}

TEST(MaskCreatorTest, ClosingFillsSmallHoles)
{
    MaskConfig config = createRedMaskConfig();

    config.closing_enabled_ = true;
    config.closing_size_ = 3;

    MaskCreator creator(config);

    cv::Mat frame(30, 30, CV_8UC3, cv::Scalar(0, 0, 0));

    cv::rectangle(
        frame,
        cv::Rect(5, 5, 20, 20),
        cv::Scalar(0, 0, 255),
        cv::FILLED
    );

    // Small black hole in the red object.
    frame.at<cv::Vec3b>(15, 15) = cv::Vec3b(0, 0, 0);

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(result.at<uchar>(15, 15), 255);
}


// ==================================================
// Filter size handling
// ==================================================

TEST(MaskCreatorTest, EvenMedianFilterSizeIsAdjusted)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.median_filter_size_ = 4;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame();

    EXPECT_NO_THROW(creator.process(frame));
}

TEST(MaskCreatorTest, EvenGaussianFilterSizeIsAdjusted)
{
    MaskConfig config = createRedMaskConfig();

    config.gaussian_filter_enabled_ = true;
    config.gaussian_filter_size_ = 4;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame();

    EXPECT_NO_THROW(creator.process(frame));
}

TEST(MaskCreatorTest, EvenOpeningSizeIsAdjusted)
{
    MaskConfig config = createRedMaskConfig();

    config.opening_enabled_ = true;
    config.opening_size_ = 4;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame();

    EXPECT_NO_THROW(creator.process(frame));
}

TEST(MaskCreatorTest, EvenClosingSizeIsAdjusted)
{
    MaskConfig config = createRedMaskConfig();

    config.closing_enabled_ = true;
    config.closing_size_ = 4;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame();

    EXPECT_NO_THROW(creator.process(frame));
}


 // ==================================================
 // Invalid input and edge cases
 // ==================================================

TEST(MaskCreatorTest, EmptyFrameIsHandledSafely)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame;

    EXPECT_NO_THROW(
        {
            cv::Mat result = creator.process(frame);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(MaskCreatorTest, EmptyFrameWithAllFiltersEnabledIsHandledSafely)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.gaussian_filter_enabled_ = true;
    config.opening_enabled_ = true;
    config.closing_enabled_ = true;
    config.size_filter_enabled_ = true;
    config.background_mode_ = 1;

    MaskCreator creator(config);

    EXPECT_NO_THROW(
        {
            cv::Mat result = creator.process(cv::Mat());
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(MaskCreatorTest, GrayscaleInputIsRejectedSafely)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(20, 20, CV_8UC1, cv::Scalar(255));

    EXPECT_NO_THROW(
        {
            cv::Mat result = creator.process(frame);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(MaskCreatorTest, FourChannelInputIsRejectedSafely)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(
        20,
        20,
        CV_8UC4,
        cv::Scalar(0, 0, 255, 255)
    );

    EXPECT_NO_THROW(
        {
            cv::Mat result = creator.process(frame);
            EXPECT_TRUE(result.empty());
        }
    );
}

TEST(MaskCreatorTest, TinyImageCanBeProcessed)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame(
        1,
        1,
        CV_8UC3,
        cv::Scalar(0, 0, 255)
    );

    cv::Mat result;

    ASSERT_NO_THROW(result = creator.process(frame));

    ASSERT_EQ(result.rows, 1);
    ASSERT_EQ(result.cols, 1);
    EXPECT_EQ(result.at<uchar>(0, 0), 255);
}

TEST(MaskCreatorTest, NegativeMedianSizeIsHandledSafely)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.median_filter_size_ = -5;

    MaskCreator creator(config);

    EXPECT_NO_THROW(
        creator.process(createRedFrame())
    );
}

TEST(MaskCreatorTest, ZeroGaussianSizeIsHandledSafely)
{
    MaskConfig config = createRedMaskConfig();

    config.gaussian_filter_enabled_ = true;
    config.gaussian_filter_size_ = 0;

    MaskCreator creator(config);

    EXPECT_NO_THROW(
        creator.process(createRedFrame())
    );
}

TEST(MaskCreatorTest, NegativeOpeningSizeIsHandledSafely)
{
    MaskConfig config = createRedMaskConfig();

    config.opening_enabled_ = true;
    config.opening_size_ = -10;

    MaskCreator creator(config);

    EXPECT_NO_THROW(
        creator.process(createRedFrame())
    );
}

TEST(MaskCreatorTest, NegativeClosingSizeIsHandledSafely)
{
    MaskConfig config = createRedMaskConfig();

    config.closing_enabled_ = true;
    config.closing_size_ = -10;

    MaskCreator creator(config);

    EXPECT_NO_THROW(
        creator.process(createRedFrame())
    );
}

// ==================================================
// HSV boundary conditions
// ==================================================

TEST(MaskCreatorTest, HueMinimumAndMaximumAreInclusive)
{
    MaskConfig config = createRedMaskConfig();

    config.hue_min_ = 0;
    config.hue_max_ = 0;

    MaskCreator creator(config);

    cv::Mat frame(
        10,
        10,
        CV_8UC3,
        cv::Scalar(0, 0, 255)
    );

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 100);
}

TEST(MaskCreatorTest, MinimumSaturationBoundaryIsInclusive)
{
    MaskConfig config = createRedMaskConfig();

    config.saturation_min_ = 255;
    config.saturation_max_ = 255;

    MaskCreator creator(config);

    cv::Mat frame(
        10,
        10,
        CV_8UC3,
        cv::Scalar(0, 0, 255)
    );

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 100);
}

TEST(MaskCreatorTest, MinimumValueBoundaryIsInclusive)
{
    MaskConfig config = createRedMaskConfig();

    config.value_min_ = 255;
    config.value_max_ = 255;

    MaskCreator creator(config);

    cv::Mat frame(
        10,
        10,
        CV_8UC3,
        cv::Scalar(0, 0, 255)
    );

    cv::Mat result = creator.process(frame);

    EXPECT_EQ(cv::countNonZero(result), 100);
}

TEST(MaskCreatorTest, InvalidHueRangeProducesEmptyMask)
{
    MaskConfig config = createRedMaskConfig();

    config.hue_min_ = 20;
    config.hue_max_ = 10;

    MaskCreator creator(config);

    cv::Mat result = creator.process(createRedFrame());

    EXPECT_EQ(cv::countNonZero(result), 0);
}

// ==================================================
// Combined filters
// ==================================================

TEST(MaskCreatorTest, AllFiltersCanBeEnabledTogether)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.median_filter_size_ = 3;

    config.gaussian_filter_enabled_ = true;
    config.gaussian_filter_size_ = 3;

    config.opening_enabled_ = true;
    config.opening_size_ = 3;

    config.closing_enabled_ = true;
    config.closing_size_ = 3;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame(100, 100);

    cv::Mat result;

    ASSERT_NO_THROW(result = creator.process(frame));

    EXPECT_EQ(result.type(), CV_8UC1);
    EXPECT_EQ(result.size(), frame.size());
}

TEST(MaskCreatorTest, DisabledFiltersDoNotChangeBasicMask)
{
    MaskConfig config = createRedMaskConfig();

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame(30, 30);

    cv::Mat expected = creator.process(frame);

    config.median_filter_enabled_ = false;
    config.gaussian_filter_enabled_ = false;
    config.opening_enabled_ = false;
    config.closing_enabled_ = false;

    creator.set_config(config);

    cv::Mat actual = creator.process(frame);

    EXPECT_EQ(
        cv::norm(expected, actual, cv::NORM_INF),
        0.0
    );
}

TEST(MaskCreatorTest, ChangingConfigMultipleTimesWorks)
{
    MaskCreator creator(createRedMaskConfig());

    cv::Mat frame = createRedFrame();

    auto first = creator.process(frame);

    MaskConfig config = createRedMaskConfig();
    config.hue_min_ = 100;
    config.hue_max_ = 130;

    creator.set_config(config);

    auto second = creator.process(frame);

    EXPECT_GT(cv::countNonZero(first), 0);
    EXPECT_EQ(cv::countNonZero(second), 0);

    creator.set_config(createRedMaskConfig());

    auto third = creator.process(frame);

    EXPECT_GT(cv::countNonZero(third), 0);
}

// ==================================================
// Input preservation
// ==================================================

TEST(MaskCreatorTest, OriginalFrameRemainsUnchangedWithAllFilters)
{
    MaskConfig config = createRedMaskConfig();

    config.median_filter_enabled_ = true;
    config.gaussian_filter_enabled_ = true;
    config.opening_enabled_ = true;
    config.closing_enabled_ = true;

    MaskCreator creator(config);

    cv::Mat frame = createRedFrame(50, 50);
    cv::Mat original = frame.clone();

    creator.process(frame);

    EXPECT_EQ(
        cv::norm(frame, original, cv::NORM_INF),
        0.0
    );
}
