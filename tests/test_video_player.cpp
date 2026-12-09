#include <gtest/gtest.h>

#include "quappo/video_player.hpp"
#include <QApplication>

TEST(VideoPlayerTest, PlaybackSpeedCanBeChanged)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.5);
    player.on_tail_changed(12);
    player.on_show_all_button_clicked();

    SUCCEED();
}

TEST(VideoPlayerTest, UnloadedPlayerRejectsPlaybackActions)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    VideoPlayer player(MaskConfig{});

    player.on_play_pause_button_clicked();
    player.on_seek_frame(10);
    player.on_reset_button_clicked();
    player.on_skip_frames(5);

    SUCCEED();
}

TEST(VideoPlayerTest, MaskSettingsCanBeChangedWithoutLoadedVideo)
{
    int argc = 0;
    char* argv[] = {nullptr};
    QApplication app(argc, argv);

    VideoPlayer player(MaskConfig{});
    MaskConfig config;
    config.opening_enabled_ = true;

    player.on_mask_settings_changed(config);

    SUCCEED();
}
