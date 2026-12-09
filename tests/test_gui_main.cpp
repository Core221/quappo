#include <gtest/gtest.h>

#include "quappo/gui/gui_main.hpp"
#include <QApplication>

TEST(GuiMainTest, Construction)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    GuiMain window;

    SUCCEED();
}

TEST(GuiMainTest, PublicSlotsAcceptComponentUpdates)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    GuiMain window;
    window.on_current_frame_changed(10);
    window.on_current_time_changed(1.25);
    window.on_total_frames_changed(100);
    window.on_total_time_changed(5.0);
    window.on_tracker_progress_changed(50);
    window.on_tracker_state_changed(true);
    window.on_video_player_state_changed(false);

    SUCCEED();
}
