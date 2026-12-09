
#include <gtest/gtest.h>

#include "quappo/video_player.hpp"

#include <limits>
#include <cmath>
#include <QTemporaryDir>
#include <map>
#include <vector>


namespace
{

constexpr int PLAYER_TEST_WIDTH = 64;
constexpr int PLAYER_TEST_HEIGHT = 48;
constexpr int PLAYER_TEST_FRAMES = 8;
constexpr double PLAYER_TEST_FPS = 20.0;

void ensure_qt_application()
{
    if (QCoreApplication::instance())
    {
        return;
    }

    static int argc = 1;
    static char app_name[] = "quappo_tests";
    static char* argv[] = {app_name, nullptr};

    static std::unique_ptr<QCoreApplication> app =
        std::make_unique<QCoreApplication>(argc, argv);
}

bool create_player_test_video(
    const QString& path,
    int frame_count = PLAYER_TEST_FRAMES,
    double fps = PLAYER_TEST_FPS)
{
    cv::VideoWriter writer(
        path.toStdString(),
        cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
        fps,
        cv::Size(PLAYER_TEST_WIDTH, PLAYER_TEST_HEIGHT)
    );

    if (!writer.isOpened())
    {
        return false;
    }

    for (int i = 0; i < frame_count; ++i)
    {
        cv::Mat frame(
            PLAYER_TEST_HEIGHT,
            PLAYER_TEST_WIDTH,
            CV_8UC3,
            cv::Scalar(i * 25, i * 25, i * 25)
        );

        writer.write(frame);
    }

    writer.release();
    return true;
}

void process_events_for(int milliseconds)
{
    QEventLoop loop;

    QTimer::singleShot(
        milliseconds,
        &loop,
        &QEventLoop::quit
    );

    loop.exec();
}

} // namespace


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

TEST(VideoPlayerTest, LoadValidVideoUpdatesMetadata)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("player_test.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});

    int frame_count = 0;
    double fps = 0.0;
    double duration = 0.0;

    QObject::connect(
        &player,
        &VideoPlayer::total_frames_changed,
        [&frame_count](int value) {
            frame_count = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::fps_changed,
        [&fps](double value) {
            fps = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::total_time_changed,
        [&duration](double value) {
            duration = value;
        }
    );

    player.on_video_path_changed(path.toStdString());

    EXPECT_EQ(frame_count, PLAYER_TEST_FRAMES);
    EXPECT_NEAR(fps, PLAYER_TEST_FPS, 0.1);
    EXPECT_NEAR(duration, 0.4, 0.05);
}

TEST(VideoPlayerTest, LoadingVideoEmitsFirstFrame)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("first_frame.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});

    int frame_signal_count = 0;
    int mask_signal_count = 0;
    QImage received_frame;

    QObject::connect(
        &player,
        &VideoPlayer::video_frame_ready,
        [&frame_signal_count, &received_frame](const QImage& image) {
            ++frame_signal_count;
            received_frame = image.copy();
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::mask_frame_ready,
        [&mask_signal_count](const QImage&) {
            ++mask_signal_count;
        }
    );

    player.on_video_path_changed(path.toStdString());

    EXPECT_GT(frame_signal_count, 0);
    EXPECT_GT(mask_signal_count, 0);

    EXPECT_FALSE(received_frame.isNull());
    EXPECT_EQ(received_frame.width(), PLAYER_TEST_WIDTH);
    EXPECT_EQ(received_frame.height(), PLAYER_TEST_HEIGHT);
}

TEST(VideoPlayerTest, SeekUpdatesFrameAndTimeline)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("seek.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    int emitted_frame = -1;
    double emitted_time = -1.0;
    int requested_frame = -1;

    QObject::connect(
        &player,
        &VideoPlayer::current_frame_changed,
        [&emitted_frame](int value) {
            emitted_frame = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::current_time_changed,
        [&emitted_time](double value) {
            emitted_time = value;
        }
    );

    QObject::connect(
        &player,
        &VideoPlayer::coordinates_requested,
        [&requested_frame](int frame, int) {
            requested_frame = frame;
        }
    );

    player.on_seek_frame(4);

    EXPECT_EQ(player.get_current_frame(), 4);
    EXPECT_EQ(emitted_frame, 4);
    EXPECT_NEAR(emitted_time, 0.2, 0.001);
    EXPECT_EQ(requested_frame, 4);
}

TEST(VideoPlayerTest, SkipFramesUpdatesTimeline)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("skip.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    double emitted_time = -1.0;

    QObject::connect(
        &player,
        &VideoPlayer::current_time_changed,
        [&emitted_time](double value) {
            emitted_time = value;
        }
    );

    player.on_skip_frames(4);

    EXPECT_EQ(player.get_current_frame(), 4);
    EXPECT_NEAR(emitted_time, 0.2, 0.001);

    player.on_skip_frames(-2);

    EXPECT_EQ(player.get_current_frame(), 2);
    EXPECT_NEAR(emitted_time, 0.1, 0.001);
}

TEST(VideoPlayerTest, SkipFramesClampsToVideoBoundaries)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("skip_boundaries.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    player.on_skip_frames(1000);

    EXPECT_EQ(
        player.get_current_frame(),
        PLAYER_TEST_FRAMES - 1
    );

    player.on_skip_frames(-1000);

    EXPECT_EQ(player.get_current_frame(), 0);
}
TEST(VideoPlayerTest, ResetUpdatesFrameAndTimeline)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("reset.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    player.on_seek_frame(5);

    double emitted_time = -1.0;

    QObject::connect(
        &player,
        &VideoPlayer::current_time_changed,
        [&emitted_time](double value) {
            emitted_time = value;
        }
    );

    player.on_reset_button_clicked();

    EXPECT_EQ(player.get_current_frame(), 0);
    EXPECT_NEAR(emitted_time, 0.0, 0.001);
}

TEST(VideoPlayerTest, PlaybackCanBePausedAndResumed)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("play_pause.avi");
    ASSERT_TRUE(create_player_test_video(path));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    std::vector<bool> states;

    QObject::connect(
        &player,
        &VideoPlayer::video_player_state_changed,
        [&states](bool playing) {
            states.push_back(playing);
        }
    );

    // Start playback
    player.on_play_pause_button_clicked();

    ASSERT_FALSE(states.empty());
    EXPECT_TRUE(states.back());

    process_events_for(100);

    const int paused_frame = player.get_current_frame();

    // Pause playback
    player.on_play_pause_button_clicked();

    ASSERT_FALSE(states.empty());
    EXPECT_FALSE(states.back());

    // Frame must not change while paused
    process_events_for(150);

    EXPECT_EQ(player.get_current_frame(), paused_frame);

    // Resume playback
    player.on_play_pause_button_clicked();

    EXPECT_TRUE(states.back());

    player.on_play_pause_button_clicked();

    EXPECT_FALSE(states.back());
}

TEST(VideoPlayerTest, PlaybackStopsAtEndOfVideo)
{
    ensure_qt_application();

    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("playback_end.avi");

    ASSERT_TRUE(create_player_test_video(
        path,
        5,
        20.0
    ));

    VideoPlayer player(MaskConfig{});
    player.on_video_path_changed(path.toStdString());

    bool stopped = false;

    QEventLoop loop;

    QObject::connect(
        &player,
        &VideoPlayer::video_player_state_changed,
        [&stopped, &loop](bool playing) {
            if (!playing)
            {
                stopped = true;
                loop.quit();
            }
        }
    );

    QTimer::singleShot(
        1500,
        &loop,
        &QEventLoop::quit
    );

    player.on_play_pause_button_clicked();

    loop.exec();

    EXPECT_TRUE(stopped);

    EXPECT_EQ(
        player.get_current_frame(),
        4
    );
}