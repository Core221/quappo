#include <gtest/gtest.h>

#include "quappo/mask/mask.hpp"


namespace
{

void observeSettingsChanged(
    Mask& mask,
    int& signal_count,
    MaskConfig& last_config)
{
    QObject::connect(
        &mask,
        &Mask::mask_settings_changed,
        [&signal_count, &last_config](const MaskConfig& config)
        {
            ++signal_count;
            last_config = config;
        }
    );
}

} // namespace


// ==================================================
// Construction
// ==================================================

TEST(MaskTest, InitialConfigIsStored)
{
    MaskConfig config;
    config.hue_min_ = 15;
    config.hue_max_ = 120;
    config.saturation_min_ = 50;
    config.value_min_ = 30;

    Mask mask(config);

    const MaskConfig result = mask.get_mask_config();

    EXPECT_EQ(result.hue_min_, 15);
    EXPECT_EQ(result.hue_max_, 120);
    EXPECT_EQ(result.saturation_min_, 50);
    EXPECT_EQ(result.value_min_, 30);
}

TEST(MaskTest, DefaultConfigIsStored)
{
    MaskConfig config;
    Mask mask(config);

    const MaskConfig result = mask.get_mask_config();

    EXPECT_EQ(result.hue_min_, 0);
    EXPECT_EQ(result.hue_max_, 179);

    EXPECT_EQ(result.saturation_min_, 0);
    EXPECT_EQ(result.saturation_max_, 255);

    EXPECT_EQ(result.value_min_, 0);
    EXPECT_EQ(result.value_max_, 255);

    EXPECT_FALSE(result.median_filter_enabled_);
    EXPECT_FALSE(result.gaussian_filter_enabled_);
    EXPECT_FALSE(result.opening_enabled_);
    EXPECT_FALSE(result.closing_enabled_);
    EXPECT_FALSE(result.size_filter_enabled_);

    EXPECT_EQ(result.background_mode_, 0);
}

TEST(MaskTest, QObjectParentIsAssigned)
{
    QObject parent;

    Mask mask(MaskConfig{}, &parent);

    EXPECT_EQ(mask.parent(), &parent);
}


// ==================================================
// Initialization
// ==================================================

TEST(MaskTest, InitEmitsSettingsRequested)
{
    Mask mask(MaskConfig{});

    int requested_count = 0;

    QObject::connect(
        &mask,
        &Mask::mask_settings_requested,
        [&requested_count]()
        {
            ++requested_count;
        }
    );

    mask.init();

    EXPECT_EQ(requested_count, 1);
}

TEST(MaskTest, InitEmitsCurrentSettings)
{
    MaskConfig config;
    config.hue_min_ = 25;
    config.hue_max_ = 90;

    Mask mask(config);

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.init();

    EXPECT_EQ(signal_count, 1);
    EXPECT_EQ(emitted_config.hue_min_, 25);
    EXPECT_EQ(emitted_config.hue_max_, 90);
}


TEST(MaskTest, InitCanBeCalledMultipleTimes)
{
    Mask mask(MaskConfig{});

    int requested_count = 0;
    int changed_count = 0;

    QObject::connect(
        &mask,
        &Mask::mask_settings_requested,
        [&requested_count]()
        {
            ++requested_count;
        }
    );

    QObject::connect(
        &mask,
        &Mask::mask_settings_changed,
        [&changed_count](const MaskConfig&)
        {
            ++changed_count;
        }
    );

    mask.init();
    mask.init();

    EXPECT_EQ(requested_count, 2);
    EXPECT_EQ(changed_count, 2);
}


// ==================================================
// HSV settings
// ==================================================

TEST(MaskTest, HueSlotsUpdateConfig)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_hue_min_changed(15);

    EXPECT_EQ(mask.get_mask_config().hue_min_, 15);
    EXPECT_EQ(signal_count, 1);

    mask.on_hue_max_changed(120);

    EXPECT_EQ(mask.get_mask_config().hue_max_, 120);
    EXPECT_EQ(signal_count, 2);
}

TEST(MaskTest, SaturationSlotsUpdateConfig)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_saturation_min_changed(40);

    EXPECT_EQ(mask.get_mask_config().saturation_min_, 40);
    EXPECT_EQ(signal_count, 1);

    mask.on_saturation_max_changed(200);

    EXPECT_EQ(mask.get_mask_config().saturation_max_, 200);
    EXPECT_EQ(signal_count, 2);
}

TEST(MaskTest, ValueSlotsUpdateConfig)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_value_min_changed(30);

    EXPECT_EQ(mask.get_mask_config().value_min_, 30);
    EXPECT_EQ(signal_count, 1);

    mask.on_value_max_changed(220);

    EXPECT_EQ(mask.get_mask_config().value_max_, 220);
    EXPECT_EQ(signal_count, 2);
}


// ==================================================
// Median filter
// ==================================================

TEST(MaskTest, MedianFilterSettingsAreUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_median_filter_selected_changed(true);

    EXPECT_TRUE(mask.get_mask_config().median_filter_enabled_);
    EXPECT_EQ(signal_count, 1);

    mask.on_median_filter_value_changed(5);

    EXPECT_EQ(mask.get_mask_config().median_filter_size_, 5);
    EXPECT_EQ(signal_count, 2);
}

TEST(MaskTest, MedianFilterCanBeDisabled)
{
    MaskConfig config;
    config.median_filter_enabled_ = true;

    Mask mask(config);

    mask.on_median_filter_selected_changed(false);

    EXPECT_FALSE(mask.get_mask_config().median_filter_enabled_);
}


// ==================================================
// Gaussian filter
// ==================================================

TEST(MaskTest, GaussianFilterSettingsAreUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_gaussian_filter_selected_changed(true);

    EXPECT_TRUE(mask.get_mask_config().gaussian_filter_enabled_);
    EXPECT_EQ(signal_count, 1);

    mask.on_gaussian_filter_value_changed(7);

    EXPECT_EQ(mask.get_mask_config().gaussian_filter_size_, 7);
    EXPECT_EQ(signal_count, 2);
}

TEST(MaskTest, GaussianFilterCanBeDisabled)
{
    MaskConfig config;
    config.gaussian_filter_enabled_ = true;

    Mask mask(config);

    mask.on_gaussian_filter_selected_changed(false);

    EXPECT_FALSE(mask.get_mask_config().gaussian_filter_enabled_);
}


// ==================================================
// Opening
// ==================================================

TEST(MaskTest, OpeningSettingsAreUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_opening_selected_changed(true);

    EXPECT_TRUE(mask.get_mask_config().opening_enabled_);
    EXPECT_EQ(signal_count, 1);

    mask.on_opening_value_changed(9);

    EXPECT_EQ(mask.get_mask_config().opening_size_, 9);
    EXPECT_EQ(signal_count, 2);
}


// ==================================================
// Closing
// ==================================================

TEST(MaskTest, ClosingSettingsAreUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_closing_selected_changed(true);

    EXPECT_TRUE(mask.get_mask_config().closing_enabled_);
    EXPECT_EQ(signal_count, 1);

    mask.on_closing_value_changed(11);

    EXPECT_EQ(mask.get_mask_config().closing_size_, 11);
    EXPECT_EQ(signal_count, 2);
}


// ==================================================
// Size filter
// ==================================================

TEST(MaskTest, SizeFilterSettingsAreUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_size_selected_changed(true);

    EXPECT_TRUE(mask.get_mask_config().size_filter_enabled_);
    EXPECT_EQ(signal_count, 1);

    mask.on_size_height_value_changed(40);

    EXPECT_EQ(mask.get_mask_config().size_height_, 40);
    EXPECT_EQ(signal_count, 2);

    mask.on_size_width_value_changed(60);

    EXPECT_EQ(mask.get_mask_config().size_width_, 60);
    EXPECT_EQ(signal_count, 3);

    mask.on_size_tolerance_value_changed(5);

    EXPECT_EQ(mask.get_mask_config().size_tolerance_, 5);
    EXPECT_EQ(signal_count, 4);
}

TEST(MaskTest, SizeFilterCanBeDisabled)
{
    MaskConfig config;
    config.size_filter_enabled_ = true;

    Mask mask(config);

    mask.on_size_selected_changed(false);

    EXPECT_FALSE(mask.get_mask_config().size_filter_enabled_);
}


// ==================================================
// Background settings
// ==================================================

TEST(MaskTest, BackgroundModeIsUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_background_mode_changed(2);

    EXPECT_EQ(mask.get_mask_config().background_mode_, 2);
    EXPECT_EQ(signal_count, 1);
}

TEST(MaskTest, BackgroundImagePathIsUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    const std::string path = "background/test.png";

    mask.on_background_image_value_changed(path);

    EXPECT_EQ(mask.get_mask_config().background_image_path_, path);
    EXPECT_EQ(signal_count, 1);
}

TEST(MaskTest, BackgroundFrameIsUpdated)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_background_frame_value_changed(120);

    EXPECT_EQ(mask.get_mask_config().background_frame_, 120);
    EXPECT_EQ(signal_count, 1);
}

TEST(MaskTest, BackgroundImagePathCanBeCleared)
{
    MaskConfig config;
    config.background_image_path_ = "background/test.png";

    Mask mask(config);

    mask.on_background_image_value_changed("");

    EXPECT_TRUE(mask.get_mask_config().background_image_path_.empty());
}


// ==================================================
// Signal behavior
// ==================================================

TEST(MaskTest, EverySettingChangeEmitsSignal)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_hue_min_changed(10);
    mask.on_hue_max_changed(100);

    mask.on_saturation_min_changed(20);
    mask.on_saturation_max_changed(200);

    mask.on_value_min_changed(30);
    mask.on_value_max_changed(220);

    mask.on_median_filter_selected_changed(true);
    mask.on_median_filter_value_changed(5);

    mask.on_gaussian_filter_selected_changed(true);
    mask.on_gaussian_filter_value_changed(7);

    mask.on_opening_selected_changed(true);
    mask.on_opening_value_changed(9);

    mask.on_closing_selected_changed(true);
    mask.on_closing_value_changed(11);

    mask.on_size_selected_changed(true);
    mask.on_size_height_value_changed(40);
    mask.on_size_width_value_changed(60);
    mask.on_size_tolerance_value_changed(5);

    mask.on_background_mode_changed(2);
    mask.on_background_image_value_changed("background.png");
    mask.on_background_frame_value_changed(100);

    EXPECT_EQ(signal_count, 21);

    EXPECT_EQ(emitted_config.hue_min_, 10);
    EXPECT_EQ(emitted_config.hue_max_, 100);
    EXPECT_EQ(emitted_config.background_mode_, 2);
    EXPECT_EQ(emitted_config.background_frame_, 100);
}

TEST(MaskTest, HueChangeEmitsUpdatedConfiguration)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_hue_min_changed(45);

    ASSERT_EQ(signal_count, 1);
    EXPECT_EQ(emitted_config.hue_min_, 45);

    mask.on_hue_max_changed(135);

    ASSERT_EQ(signal_count, 2);
    EXPECT_EQ(emitted_config.hue_min_, 45);
    EXPECT_EQ(emitted_config.hue_max_, 135);
}

TEST(MaskTest, RepeatedIdenticalSettingChangeHasConsistentSignalBehavior)
{
    Mask mask(MaskConfig{});

    int signal_count = 0;
    MaskConfig emitted_config;

    observeSettingsChanged(mask, signal_count, emitted_config);

    mask.on_hue_min_changed(20);
    mask.on_hue_min_changed(20);

    EXPECT_EQ(mask.get_mask_config().hue_min_, 20);
    EXPECT_EQ(signal_count, 2);
}

TEST(MaskTest, ChangingOneFilterDoesNotModifyOtherFilterSettings)
{
    Mask mask(MaskConfig{});

    mask.on_median_filter_selected_changed(true);
    mask.on_median_filter_value_changed(5);

    mask.on_gaussian_filter_selected_changed(true);
    mask.on_gaussian_filter_value_changed(7);

    const MaskConfig config = mask.get_mask_config();

    EXPECT_TRUE(config.median_filter_enabled_);
    EXPECT_EQ(config.median_filter_size_, 5);

    EXPECT_TRUE(config.gaussian_filter_enabled_);
    EXPECT_EQ(config.gaussian_filter_size_, 7);

    EXPECT_FALSE(config.opening_enabled_);
    EXPECT_FALSE(config.closing_enabled_);
    EXPECT_FALSE(config.size_filter_enabled_);
}

TEST(MaskTest, BackgroundSettingsArePreservedIndependently)
{
    Mask mask(MaskConfig{});

    mask.on_background_mode_changed(2);
    mask.on_background_image_value_changed("background.png");
    mask.on_background_frame_value_changed(120);

    const MaskConfig config = mask.get_mask_config();

    EXPECT_EQ(config.background_mode_, 2);
    EXPECT_EQ(config.background_image_path_, "background.png");
    EXPECT_EQ(config.background_frame_, 120);
}

TEST(MaskTest, InitPreservesConfiguration)
{
    MaskConfig config;
    config.hue_min_ = 25;
    config.hue_max_ = 90;
    config.median_filter_enabled_ = true;
    config.median_filter_size_ = 5;
    config.background_mode_ = 2;

    Mask mask(config);

    mask.init();

    const MaskConfig result = mask.get_mask_config();

    EXPECT_EQ(result.hue_min_, 25);
    EXPECT_EQ(result.hue_max_, 90);
    EXPECT_TRUE(result.median_filter_enabled_);
    EXPECT_EQ(result.median_filter_size_, 5);
    EXPECT_EQ(result.background_mode_, 2);
}
