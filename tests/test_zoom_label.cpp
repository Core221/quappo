#include <gtest/gtest.h>

#include "quappo/gui/zoom_label.hpp"
#include <QApplication>

TEST(ZoomLabelTest, ZoomSettings)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    ZoomLabel label;
    label.setZoomPercent(150.0);
    label.setZoomStepPercent(10.0);
    label.setAlignment(Qt::AlignCenter);
    label.setTransformationMode(Qt::SmoothTransformation);

    SUCCEED();
}

TEST(ZoomLabelTest, SetAndDisplayImage)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    ZoomLabel label;
    QImage image(64, 48, QImage::Format_RGB888);
    image.fill(Qt::blue);

    label.setImage(image);
    label.display();

    SUCCEED();
}
