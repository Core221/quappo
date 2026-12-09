#include <gtest/gtest.h>

#include "quappo/mask/mask.hpp"

TEST(MaskTest, InitialConfigAndInit)
{
    MaskConfig config;
    config.hue_min_ = 15;
    config.hue_max_ = 140;

    Mask mask(config);

    EXPECT_EQ(mask.get_mask_config().hue_min_, 15);
    EXPECT_EQ(mask.get_mask_config().hue_max_, 140);
}

TEST(MaskTest, HSVAndFilterSlotsUpdateConfig)
{
    Mask mask(MaskConfig{});

    mask.on_hue_min_changed(5);
    mask.on_hue_max_changed(175);
    mask.on_saturation_min_changed(40);
    mask.on_saturation_max_changed(220);
    mask.on_value_min_changed(30);
    mask.on_value_max_changed(250);
    mask.on_median_filter_selected_changed(true);
    mask.on_median_filter_value_changed(5);
    mask.on_gaussian_filter_selected_changed(true);
    mask.on_gaussian_filter_value_changed(7);

    const MaskConfig config = mask.get_mask_config();
    EXPECT_EQ(config.hue_min_, 5);
    EXPECT_EQ(config.hue_max_, 175);
    EXPECT_EQ(config.saturation_min_, 40);
    EXPECT_EQ(config.saturation_max_, 220);
    EXPECT_EQ(config.value_min_, 30);
    EXPECT_EQ(config.value_max_, 250);
    EXPECT_TRUE(config.median_filter_enabled_);
    EXPECT_EQ(config.median_filter_size_, 5);
    EXPECT_TRUE(config.gaussian_filter_enabled_);
    EXPECT_EQ(config.gaussian_filter_size_, 7);
}

TEST(MaskTest, MorphologySizeAndBackgroundSlotsUpdateConfig)
{
    Mask mask(MaskConfig{});

    mask.on_opening_selected_changed(true);
    mask.on_opening_value_changed(9);
    mask.on_closing_selected_changed(true);
    mask.on_closing_value_changed(11);
    mask.on_size_selected_changed(true);
    mask.on_size_height_value_changed(80);
    mask.on_size_width_value_changed(60);
    mask.on_size_tolerance_value_changed(5);
    mask.on_background_mode_changed(2);
    mask.on_background_image_value_changed("background.png");
    mask.on_background_frame_value_changed(42);

    const MaskConfig config = mask.get_mask_config();
    EXPECT_TRUE(config.opening_enabled_);
    EXPECT_EQ(config.opening_size_, 9);
    EXPECT_TRUE(config.closing_enabled_);
    EXPECT_EQ(config.closing_size_, 11);
    EXPECT_TRUE(config.size_filter_enabled_);
    EXPECT_EQ(config.size_height_, 80);
    EXPECT_EQ(config.size_width_, 60);
    EXPECT_EQ(config.size_tolerance_, 5);
    EXPECT_EQ(config.background_mode_, 2);
    EXPECT_EQ(config.background_image_path_, "background.png");
    EXPECT_EQ(config.background_frame_, 42);
}
