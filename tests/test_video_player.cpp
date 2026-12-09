
#include <gtest/gtest.h>

#include "quappo/video_player.hpp"

#include <limits>
#include <cmath>
#include <map>
#include <vector>

// ==================================================
// Construction
// ==================================================

TEST(VideoPlayerTest, Construction)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
    EXPECT_EQ(player.get_tail_length(), 0);
}

TEST(VideoPlayerTest, ConstructionWithCustomMaskConfig)
{
    MaskConfig config;
    config.hue_min_ = 20;
    config.hue_max_ = 150;
    config.median_filter_enabled_ = true;

    EXPECT_NO_THROW({
        VideoPlayer player(config);
    });
}

// ==================================================
// Playback speed
// ==================================================

TEST(VideoPlayerTest, AcceptsPositivePlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.5);

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 2.5);
}

TEST(VideoPlayerTest, AcceptsSlowMotionPlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(0.5);

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 0.5);
}

TEST(VideoPlayerTest, PlaybackSpeedCanBeChangedRepeatedly)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.0);
    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 2.0);

    player.on_playback_speed_changed(0.5);
    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 0.5);

    player.on_playback_speed_changed(1.0);
    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

TEST(VideoPlayerTest, RejectsZeroPlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(0.0);

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

TEST(VideoPlayerTest, RejectsNegativePlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(-1.0);

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

TEST(VideoPlayerTest, RejectsNaNPlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(
        std::numeric_limits<double>::quiet_NaN()
    );

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

TEST(VideoPlayerTest, RejectsInfinitePlaybackSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(
        std::numeric_limits<double>::infinity()
    );

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

TEST(VideoPlayerTest, InvalidSpeedDoesNotOverwritePreviousValidSpeed)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(2.0);
    player.on_playback_speed_changed(-5.0);

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 2.0);
}

TEST(VideoPlayerTest, NegativeInfinityPlaybackSpeedIsRejected)
{
    VideoPlayer player(MaskConfig{});

    player.on_playback_speed_changed(
        -std::numeric_limits<double>::infinity()
    );

    EXPECT_DOUBLE_EQ(player.get_playback_speed(), 1.0);
}

// ==================================================
// Unloaded video
// ==================================================

TEST(VideoPlayerTest, UnloadedPlayerRejectsPlaybackActions)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_play_pause_button_clicked());
    EXPECT_NO_THROW(player.on_seek_frame(10));
    EXPECT_NO_THROW(player.on_reset_button_clicked());
    EXPECT_NO_THROW(player.on_skip_frames(5));
}

TEST(VideoPlayerTest, UnloadedPlayerDoesNotEmitPlaybackState)
{
    VideoPlayer player(MaskConfig{});

    int signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::video_player_state_changed,
        [&signal_count](bool) {
            ++signal_count;
        }
    );

    player.on_play_pause_button_clicked();

    EXPECT_EQ(signal_count, 0);
}

TEST(VideoPlayerTest, UnloadedPlayerDoesNotRequestCoordinates)
{
    VideoPlayer player(MaskConfig{});

    int signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::coordinates_requested,
        [&signal_count](int, int) {
            ++signal_count;
        }
    );

    player.on_seek_frame(10);
    player.on_reset_button_clicked();
    player.on_skip_frames(5);

    EXPECT_EQ(signal_count, 0);
}

TEST(VideoPlayerTest, UnloadedPlayerCanSeekRepeatedly)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_seek_frame(0));
    EXPECT_NO_THROW(player.on_seek_frame(100));
    EXPECT_NO_THROW(player.on_seek_frame(-1));
}

TEST(VideoPlayerTest, UnloadedPlayerCanSkipInBothDirections)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_skip_frames(10));
    EXPECT_NO_THROW(player.on_skip_frames(-10));
}

// ==================================================
// Tail management
// ==================================================

TEST(VideoPlayerTest, TailLengthCanBeChanged)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_tail_changed(12));
}

TEST(VideoPlayerTest, TailLengthCanBeSetToZero)
{
    VideoPlayer player(MaskConfig{});

    player.on_tail_changed(0);

    EXPECT_EQ(player.get_tail_length(), 0);
}

TEST(VideoPlayerTest, TailLengthCanBeChangedRepeatedly)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_tail_changed(10));
    EXPECT_NO_THROW(player.on_tail_changed(20));
    EXPECT_NO_THROW(player.on_tail_changed(0));
}

TEST(VideoPlayerTest, AcceptsPositiveTailLength)
{
    VideoPlayer player(MaskConfig{});

    player.on_tail_changed(20);

    EXPECT_EQ(player.get_tail_length(), 20);
}

TEST(VideoPlayerTest, RejectsNegativeTailLength)
{
    VideoPlayer player(MaskConfig{});

    player.on_tail_changed(-5);

    EXPECT_EQ(player.get_tail_length(), 0);
}

TEST(VideoPlayerTest, NegativeTailLengthAfterValidValueBecomesZero)
{
    VideoPlayer player(MaskConfig{});

    player.on_tail_changed(10);
    EXPECT_EQ(player.get_tail_length(), 10);

    player.on_tail_changed(-1);

    EXPECT_EQ(player.get_tail_length(), 0);
}

TEST(VideoPlayerTest, ShowAllEmitsTotalFrameCount)
{
    VideoPlayer player(MaskConfig{});

    int emitted_value = -1;
    int signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::tail_changed,
        [&emitted_value, &signal_count](int value) {
            emitted_value = value;
            ++signal_count;
        }
    );

    player.on_show_all_button_clicked();

    EXPECT_EQ(signal_count, 1);
    EXPECT_EQ(emitted_value, 0);
}

// ==================================================
// Mask settings
// ==================================================

TEST(VideoPlayerTest, MaskSettingsCanBeChangedWithoutLoadedVideo)
{
    VideoPlayer player(MaskConfig{});

    MaskConfig config;
    config.opening_enabled_ = true;

    EXPECT_NO_THROW(player.on_mask_settings_changed(config));
}

TEST(VideoPlayerTest, MaskSettingsCanBeChangedRepeatedly)
{
    VideoPlayer player(MaskConfig{});

    MaskConfig first;
    first.median_filter_enabled_ = true;

    MaskConfig second;
    second.gaussian_filter_enabled_ = true;

    EXPECT_NO_THROW(player.on_mask_settings_changed(first));
    EXPECT_NO_THROW(player.on_mask_settings_changed(second));
}

TEST(VideoPlayerTest, MaskSettingsCanBeReset)
{
    VideoPlayer player(MaskConfig{});

    MaskConfig config;
    config.opening_enabled_ = true;

    player.on_mask_settings_changed(config);

    EXPECT_NO_THROW(
        player.on_mask_settings_changed(MaskConfig{})
    );
}

// ==================================================
// Coordinate rendering
// ==================================================

TEST(VideoPlayerTest, CoordinatesReadyWithoutVideoDoesNotCrash)
{
    VideoPlayer player(MaskConfig{});

    const std::map<std::string, std::vector<QPointF>> coordinates;

    EXPECT_NO_THROW(
        player.on_coordinates_ready(coordinates)
    );
}

TEST(VideoPlayerTest, EmptyCoordinatesWithoutVideoAreIgnored)
{
    VideoPlayer player(MaskConfig{});

    const std::map<std::string, std::vector<QPointF>> coordinates = {
        {"sample-1", {}},
        {"sample-2", {}}
    };

    EXPECT_NO_THROW(
        player.on_coordinates_ready(coordinates)
    );
}

// ==================================================
// CSV interaction
// ==================================================

TEST(VideoPlayerTest, LoadCsvWithoutVideoDoesNotCrash)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(player.on_load_csv_button_changed());
}

TEST(VideoPlayerTest, LoadCsvWithoutVideoDoesNotRequestCoordinates)
{
    VideoPlayer player(MaskConfig{});

    int signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::coordinates_requested,
        [&signal_count](int, int) {
            ++signal_count;
        }
    );

    player.on_load_csv_button_changed();

    EXPECT_EQ(signal_count, 0);
}

// ==================================================
// Invalid video paths
// ==================================================

TEST(VideoPlayerTest, InvalidVideoPathDoesNotCrash)
{
    VideoPlayer player(MaskConfig{});

    EXPECT_NO_THROW(
        player.on_video_path_changed(
            "this_file_does_not_exist.mp4"
        )
    );
}

TEST(VideoPlayerTest, InvalidVideoPathDoesNotEmitVideoInformation)
{
    VideoPlayer player(MaskConfig{});

    int frame_signal_count = 0;
    int time_signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::total_frames_changed,
        [&frame_signal_count](int) {
            ++frame_signal_count;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::total_time_changed,
        [&time_signal_count](double) {
            ++time_signal_count;
        }
    );

    player.on_video_path_changed(
        "this_file_does_not_exist.mp4"
    );

    EXPECT_EQ(frame_signal_count, 0);
    EXPECT_EQ(time_signal_count, 0);
}

TEST(VideoPlayerTest, NegativeFrameIndexIsRejected)
{
    VideoPlayer player(MaskConfig{});

    int signal_count = 0;

    QObject::connect(
        &player,
        &VideoPlayer::coordinates_requested,
        [&signal_count](int, int) {
            ++signal_count;
        }
    );

    player.on_seek_frame(-1);

    EXPECT_EQ(signal_count, 0);
}
