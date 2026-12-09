
#include <gtest/gtest.h>

#include "quappo/gui/gui_mask.hpp"

#include "quappo/gui/range_slider.hpp"

// ==================================================
// Construction
// ==================================================

TEST(GuiMaskTest, Construction)
{
    GuiMask window;

    EXPECT_FALSE(window.isVisible());
}

TEST(GuiMaskTest, ConstructionAndRequestedSettings)
{
    GuiMask window;

    EXPECT_NO_THROW(window.on_mask_settings_requested());
}


// ==================================================
// Frame updates
// ==================================================

TEST(GuiMaskTest, CurrentFrameChangedDoesNotCrash)
{
    GuiMask window;

    EXPECT_NO_THROW(window.on_current_frame_changed(5));
}

TEST(GuiMaskTest, TotalFramesChangedDoesNotCrash)
{
    GuiMask window;

    EXPECT_NO_THROW(window.on_total_frames_changed(100));
}

TEST(GuiMaskTest, NegativeCurrentFrameDoesNotCrash)
{
    GuiMask window;

    EXPECT_NO_THROW(window.on_current_frame_changed(-1));
}

TEST(GuiMaskTest, ZeroTotalFramesDoesNotCrash)
{
    GuiMask window;

    EXPECT_NO_THROW(window.on_total_frames_changed(0));
}


// ==================================================
// Visibility
// ==================================================

TEST(GuiMaskTest, ShowMaskSettingsMakesWindowVisible)
{
    GuiMask window;

    window.show_mask_settings();

    EXPECT_TRUE(window.isVisible());
}

TEST(GuiMaskTest, ShowMaskSettingsCanBeCalledRepeatedly)
{
    GuiMask window;

    window.show_mask_settings();
    window.show_mask_settings();

    EXPECT_TRUE(window.isVisible());
}


// ==================================================
// Settings signals
// ==================================================

TEST(GuiMaskTest, RequestedSettingsEmitsHsvSignals)
{
    GuiMask window;

    int hue_min_count = 0;
    int hue_max_count = 0;
    int saturation_min_count = 0;
    int saturation_max_count = 0;
    int value_min_count = 0;
    int value_max_count = 0;

    QObject::connect(
        &window, &GuiMask::hue_min_changed,
        [&hue_min_count](int) { ++hue_min_count; }
    );

    QObject::connect(
        &window, &GuiMask::hue_max_changed,
        [&hue_max_count](int) { ++hue_max_count; }
    );

    QObject::connect(
        &window, &GuiMask::saturation_min_changed,
        [&saturation_min_count](int) { ++saturation_min_count; }
    );

    QObject::connect(
        &window, &GuiMask::saturation_max_changed,
        [&saturation_max_count](int) { ++saturation_max_count; }
    );

    QObject::connect(
        &window, &GuiMask::value_min_changed,
        [&value_min_count](int) { ++value_min_count; }
    );

    QObject::connect(
        &window, &GuiMask::value_max_changed,
        [&value_max_count](int) { ++value_max_count; }
    );

    window.on_mask_settings_requested();

    EXPECT_EQ(hue_min_count, 1);
    EXPECT_EQ(hue_max_count, 1);
    EXPECT_EQ(saturation_min_count, 1);
    EXPECT_EQ(saturation_max_count, 1);
    EXPECT_EQ(value_min_count, 1);
    EXPECT_EQ(value_max_count, 1);
}

TEST(GuiMaskTest, RequestedSettingsEmitsFilterSignals)
{
    GuiMask window;

    int median_count = 0;
    int gaussian_count = 0;
    int opening_count = 0;
    int closing_count = 0;
    int size_count = 0;

    QObject::connect(
        &window, &GuiMask::median_filter_selected_changed,
        [&median_count](bool) { ++median_count; }
    );

    QObject::connect(
        &window, &GuiMask::gaussian_filter_selected_changed,
        [&gaussian_count](bool) { ++gaussian_count; }
    );

    QObject::connect(
        &window, &GuiMask::opening_selected_changed,
        [&opening_count](bool) { ++opening_count; }
    );

    QObject::connect(
        &window, &GuiMask::closing_selected_changed,
        [&closing_count](bool) { ++closing_count; }
    );

    QObject::connect(
        &window, &GuiMask::size_selected_changed,
        [&size_count](bool) { ++size_count; }
    );

    window.on_mask_settings_requested();

    EXPECT_EQ(median_count, 1);
    EXPECT_EQ(gaussian_count, 1);
    EXPECT_EQ(opening_count, 1);
    EXPECT_EQ(closing_count, 1);
    EXPECT_EQ(size_count, 1);
}


// ==================================================
// Background settings
// ==================================================

TEST(GuiMaskTest, RequestedSettingsEmitsBackgroundSignals)
{
    GuiMask window;

    int mode_count = 0;
    int image_count = 0;
    int frame_count = 0;

    QObject::connect(
        &window, &GuiMask::background_mode_changed,
        [&mode_count](int) { ++mode_count; }
    );

    QObject::connect(
        &window, &GuiMask::background_image_value_changed,
        [&image_count](const std::string&) { ++image_count; }
    );

    QObject::connect(
        &window, &GuiMask::background_frame_value_changed,
        [&frame_count](int) { ++frame_count; }
    );

    window.on_mask_settings_requested();

    EXPECT_EQ(mode_count, 1);
    EXPECT_EQ(image_count, 1);
    EXPECT_EQ(frame_count, 1);
}


 
// ==================================================
// HSV Range Sliders
// ==================================================

TEST(GuiMaskTest, HsvSlidersHaveCorrectRanges)
{
    GuiMask window;

    auto* hue = window.findChild<RangeSlider*>("hue_slider");
    auto* saturation = window.findChild<RangeSlider*>("saturation_slider");
    auto* value = window.findChild<RangeSlider*>("value_slider");

    ASSERT_NE(hue, nullptr);
    ASSERT_NE(saturation, nullptr);
    ASSERT_NE(value, nullptr);

    EXPECT_EQ(hue->GetMinimun(), 0);
    EXPECT_EQ(hue->GetMaximun(), 180);

    EXPECT_EQ(saturation->GetMinimun(), 0);
    EXPECT_EQ(saturation->GetMaximun(), 255);

    EXPECT_EQ(value->GetMinimun(), 0);
    EXPECT_EQ(value->GetMaximun(), 255);
}

TEST(GuiMaskTest, HueSliderUpdatesValuesAndEmitsSignals)
{
    GuiMask window;

    auto* slider = window.findChild<RangeSlider*>("hue_slider");
    auto* min_edit = window.findChild<QLineEdit*>("hue_min_edit");
    auto* max_edit = window.findChild<QLineEdit*>("hue_max_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(min_edit, nullptr);
    ASSERT_NE(max_edit, nullptr);

    int min_signal = -1;
    int max_signal = -1;

    QObject::connect(
        &window, &GuiMask::hue_min_changed,
        [&min_signal](int value) { min_signal = value; }
    );

    QObject::connect(
        &window, &GuiMask::hue_max_changed,
        [&max_signal](int value) { max_signal = value; }
    );

    slider->setLowerValue(25);
    slider->setUpperValue(160);

    EXPECT_EQ(slider->GetLowerValue(), 25);
    EXPECT_EQ(slider->GetUpperValue(), 160);

    EXPECT_EQ(min_edit->text(), "25");
    EXPECT_EQ(max_edit->text(), "160");

    EXPECT_EQ(min_signal, 25);
    EXPECT_EQ(max_signal, 160);
}

TEST(GuiMaskTest, SaturationSliderUpdatesValuesAndEmitsSignals)
{
    GuiMask window;

    auto* slider = window.findChild<RangeSlider*>("saturation_slider");
    auto* min_edit = window.findChild<QLineEdit*>("saturation_min_edit");
    auto* max_edit = window.findChild<QLineEdit*>("saturation_max_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(min_edit, nullptr);
    ASSERT_NE(max_edit, nullptr);

    int min_signal = -1;
    int max_signal = -1;

    QObject::connect(
        &window, &GuiMask::saturation_min_changed,
        [&min_signal](int value) { min_signal = value; }
    );

    QObject::connect(
        &window, &GuiMask::saturation_max_changed,
        [&max_signal](int value) { max_signal = value; }
    );

    slider->setLowerValue(40);
    slider->setUpperValue(200);

    EXPECT_EQ(min_edit->text(), "40");
    EXPECT_EQ(max_edit->text(), "200");

    EXPECT_EQ(min_signal, 40);
    EXPECT_EQ(max_signal, 200);
}

TEST(GuiMaskTest, ValueSliderUpdatesValuesAndEmitsSignals)
{
    GuiMask window;

    auto* slider = window.findChild<RangeSlider*>("value_slider");
    auto* min_edit = window.findChild<QLineEdit*>("value_min_edit");
    auto* max_edit = window.findChild<QLineEdit*>("value_max_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(min_edit, nullptr);
    ASSERT_NE(max_edit, nullptr);

    int min_signal = -1;
    int max_signal = -1;

    QObject::connect(
        &window, &GuiMask::value_min_changed,
        [&min_signal](int value) { min_signal = value; }
    );

    QObject::connect(
        &window, &GuiMask::value_max_changed,
        [&max_signal](int value) { max_signal = value; }
    );

    slider->setLowerValue(50);
    slider->setUpperValue(220);

    EXPECT_EQ(min_edit->text(), "50");
    EXPECT_EQ(max_edit->text(), "220");

    EXPECT_EQ(min_signal, 50);
    EXPECT_EQ(max_signal, 220);
}


// ==================================================
// Filter Sliders
// ==================================================

TEST(GuiMaskTest, FilterSlidersHaveCorrectRanges)
{
    GuiMask window;

    auto* median = window.findChild<QSlider*>("median_filter_slider");
    auto* gaussian = window.findChild<QSlider*>("gaussian_filter_slider");
    auto* opening = window.findChild<QSlider*>("opening_slider");
    auto* closing = window.findChild<QSlider*>("closing_slider");
    auto* tolerance = window.findChild<QSlider*>("size_tolerance_slider");

    ASSERT_NE(median, nullptr);
    ASSERT_NE(gaussian, nullptr);
    ASSERT_NE(opening, nullptr);
    ASSERT_NE(closing, nullptr);
    ASSERT_NE(tolerance, nullptr);

    EXPECT_EQ(median->minimum(), 1);
    EXPECT_EQ(median->maximum(), 15);

    EXPECT_EQ(gaussian->minimum(), 1);
    EXPECT_EQ(gaussian->maximum(), 100);

    EXPECT_EQ(opening->minimum(), 1);
    EXPECT_EQ(opening->maximum(), 100);

    EXPECT_EQ(closing->minimum(), 1);
    EXPECT_EQ(closing->maximum(), 100);

    EXPECT_EQ(tolerance->minimum(), 0);
    EXPECT_EQ(tolerance->maximum(), 100);
}

TEST(GuiMaskTest, MedianSliderUpdatesEditAndEmitsSignal)
{
    GuiMask window;

    auto* slider = window.findChild<QSlider*>("median_filter_slider");
    auto* edit = window.findChild<QLineEdit*>("median_filter_size_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(edit, nullptr);

    int emitted_value = -1;

    QObject::connect(
        &window, &GuiMask::median_filter_value_changed,
        [&emitted_value](int value) { emitted_value = value; }
    );

    slider->setValue(7);

    EXPECT_EQ(edit->text(), "7");
    EXPECT_EQ(emitted_value, 7);
}

TEST(GuiMaskTest, GaussianSliderUpdatesEditAndEmitsSignal)
{
    GuiMask window;

    auto* slider = window.findChild<QSlider*>("gaussian_filter_slider");
    auto* edit = window.findChild<QLineEdit*>("gaussian_filter_size_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(edit, nullptr);

    int emitted_value = -1;

    QObject::connect(
        &window, &GuiMask::gaussian_filter_value_changed,
        [&emitted_value](int value) { emitted_value = value; }
    );

    slider->setValue(25);

    EXPECT_EQ(edit->text(), "25");
    EXPECT_EQ(emitted_value, 25);
}

TEST(GuiMaskTest, OpeningSliderUpdatesEditAndEmitsSignal)
{
    GuiMask window;

    auto* slider = window.findChild<QSlider*>("opening_slider");
    auto* edit = window.findChild<QLineEdit*>("opening_size_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(edit, nullptr);

    int emitted_value = -1;

    QObject::connect(
        &window, &GuiMask::opening_value_changed,
        [&emitted_value](int value) { emitted_value = value; }
    );

    slider->setValue(30);

    EXPECT_EQ(edit->text(), "30");
    EXPECT_EQ(emitted_value, 30);
}

TEST(GuiMaskTest, ClosingSliderUpdatesEditAndEmitsSignal)
{
    GuiMask window;

    auto* slider = window.findChild<QSlider*>("closing_slider");
    auto* edit = window.findChild<QLineEdit*>("closing_size_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(edit, nullptr);

    int emitted_value = -1;

    QObject::connect(
        &window, &GuiMask::closing_value_changed,
        [&emitted_value](int value) { emitted_value = value; }
    );

    slider->setValue(45);

    EXPECT_EQ(edit->text(), "45");
    EXPECT_EQ(emitted_value, 45);
}

TEST(GuiMaskTest, SizeToleranceSliderUpdatesEditAndEmitsSignal)
{
    GuiMask window;

    auto* slider = window.findChild<QSlider*>("size_tolerance_slider");
    auto* edit = window.findChild<QLineEdit*>("size_tolerance_edit");

    ASSERT_NE(slider, nullptr);
    ASSERT_NE(edit, nullptr);

    int emitted_value = -1;

    QObject::connect(
        &window, &GuiMask::size_tolerance_value_changed,
        [&emitted_value](int value) { emitted_value = value; }
    );

    slider->setValue(65);

    EXPECT_EQ(edit->text(), "65");
    EXPECT_EQ(emitted_value, 65);
}


// ==================================================
// Filter Slider Boundaries
// ==================================================

TEST(GuiMaskTest, FilterSlidersClampValuesToTheirRanges)
{
    GuiMask window;

    auto* median = window.findChild<QSlider*>("median_filter_slider");
    auto* gaussian = window.findChild<QSlider*>("gaussian_filter_slider");
    auto* tolerance = window.findChild<QSlider*>("size_tolerance_slider");

    ASSERT_NE(median, nullptr);
    ASSERT_NE(gaussian, nullptr);
    ASSERT_NE(tolerance, nullptr);

    median->setValue(100);
    EXPECT_EQ(median->value(), 15);

    median->setValue(-10);
    EXPECT_EQ(median->value(), 1);

    gaussian->setValue(200);
    EXPECT_EQ(gaussian->value(), 100);

    gaussian->setValue(-10);
    EXPECT_EQ(gaussian->value(), 1);

    tolerance->setValue(200);
    EXPECT_EQ(tolerance->value(), 100);

    tolerance->setValue(-10);
    EXPECT_EQ(tolerance->value(), 0);
}
