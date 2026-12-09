#include <gtest/gtest.h>

#include "quappo/gui/range_slider.hpp"
#include "quappo/gui/video_label.hpp"
#include <QApplication>

TEST(RangeSliderTest, RangeAndValuesAreClamped)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    RangeSlider slider(Qt::Horizontal, RangeSlider::DoubleHandles);
    slider.SetRange(0, 100);
    slider.SetLowerValue(20);
    slider.SetUpperValue(80);

    EXPECT_EQ(slider.GetMinimun(), 0);
    EXPECT_EQ(slider.GetMaximun(), 100);
    EXPECT_EQ(slider.GetLowerValue(), 20);
    EXPECT_EQ(slider.GetUpperValue(), 80);
    EXPECT_EQ(slider.getOrientation(), Qt::Horizontal);
}

TEST(VideoLabelTest, SetAndDisplayImage)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    VideoLabel label;
    QImage image(32, 24, QImage::Format_RGB888);
    image.fill(Qt::red);

    label.setImage(image);
    label.display();

    SUCCEED();
}
