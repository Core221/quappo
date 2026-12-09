#include <gtest/gtest.h>

#include "quappo/gui/gui_mask.hpp"
#include <QApplication>

TEST(GuiMaskTest, ConstructionAndRequestedSettings)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    GuiMask window;
    window.on_current_frame_changed(5);
    window.on_total_frames_changed(20);
    window.on_mask_settings_requested();

    SUCCEED();
}
