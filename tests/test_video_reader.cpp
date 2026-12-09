
#include <gtest/gtest.h>
#include "quappo/video_reader.hpp"

#include <QTemporaryDir>

#include <opencv2/opencv.hpp>

#include <string>

namespace
{

constexpr int VIDEO_WIDTH = 32;
constexpr int VIDEO_HEIGHT = 24;
constexpr double VIDEO_FPS = 10.0;
constexpr int VIDEO_FRAME_COUNT = 5;

bool create_test_video(
    const QString& path,
    int frame_count = VIDEO_FRAME_COUNT,
    int width = VIDEO_WIDTH,
    int height = VIDEO_HEIGHT,
    double fps = VIDEO_FPS)
{
    cv::VideoWriter writer(
        path.toStdString(),
        cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
        fps,
        cv::Size(width, height)
    );

    if (!writer.isOpened())
    {
        return false;
    }

    for (int i = 0; i < frame_count; ++i)
    {
        cv::Mat frame(
            height,
            width,
            CV_8UC3,
            cv::Scalar(i * 40, i * 40, i * 40)
        );

        writer.write(frame);
    }

    writer.release();
    return true;
}

TEST(VideoReaderTest, InitiallyNotLoaded)
{
    VideoReader reader;

    EXPECT_FALSE(reader.is_loaded());
    EXPECT_EQ(reader.get_total_frames(), 0);
    EXPECT_DOUBLE_EQ(reader.get_total_time(), 0.0);
    EXPECT_DOUBLE_EQ(reader.get_fps(), 0.0);
    EXPECT_EQ(reader.get_video_width(), 0);
    EXPECT_EQ(reader.get_video_height(), 0);
    EXPECT_TRUE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.seek_frame(0).empty());
}

TEST(VideoReaderTest, MissingVideoDoesNotLoad)
{
    VideoReader reader;

    EXPECT_FALSE(reader.load_video("/definitely/missing/quappo.mp4"));
    EXPECT_FALSE(reader.is_loaded());
}

TEST(VideoReaderTest, EmptyPathDoesNotLoad)
{
    VideoReader reader;

    EXPECT_FALSE(reader.load_video(""));
    EXPECT_FALSE(reader.is_loaded());
}

TEST(VideoReaderTest, InvalidVideoFileDoesNotLoad)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("invalid_video.mp4");

    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly));
    file.write("This is not a valid video file.");
    file.close();

    VideoReader reader;

    EXPECT_FALSE(reader.load_video(path.toStdString()));
    EXPECT_FALSE(reader.is_loaded());
}

TEST(VideoReaderTest, SkipFrameDoesNothingWhenNotLoaded)
{
    VideoReader reader;

    EXPECT_NO_THROW(reader.skip_frame());
    EXPECT_FALSE(reader.is_loaded());
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, SeekFrameDoesNothingWhenNotLoaded)
{
    VideoReader reader;

    EXPECT_TRUE(reader.seek_frame(0).empty());
    EXPECT_TRUE(reader.seek_frame(10).empty());
    EXPECT_TRUE(reader.seek_frame(-1).empty());
}

TEST(VideoReaderTest, LoadValidVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("test_video.avi");
    ASSERT_TRUE(create_test_video(path)) << "Could not create test video.";

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));
    EXPECT_TRUE(reader.is_loaded());
}

TEST(VideoReaderTest, GetVideoMetadata)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("metadata_video.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_EQ(reader.get_total_frames(), VIDEO_FRAME_COUNT);
    EXPECT_NEAR(reader.get_fps(), VIDEO_FPS, 0.1);
    EXPECT_EQ(reader.get_video_width(), VIDEO_WIDTH);
    EXPECT_EQ(reader.get_video_height(), VIDEO_HEIGHT);
    EXPECT_NEAR(reader.get_total_time(), 0.5, 0.05);
}

TEST(VideoReaderTest, GetNextFrameReturnsValidFrame)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("next_frame.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    cv::Mat frame = reader.get_next_frame();

    EXPECT_FALSE(frame.empty());
    EXPECT_EQ(frame.cols, VIDEO_WIDTH);
    EXPECT_EQ(frame.rows, VIDEO_HEIGHT);
    EXPECT_EQ(frame.type(), CV_8UC3);
}

TEST(VideoReaderTest, GetNextFrameReturnsFramesSequentially)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("sequential.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        cv::Mat frame = reader.get_next_frame();
        ASSERT_FALSE(frame.empty()) << "Failed to read frame " << i;
    }
}

TEST(VideoReaderTest, GetNextFrameReturnsEmptyAfterEndOfVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("end_of_video.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        ASSERT_FALSE(reader.get_next_frame().empty());
    }

    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, RepeatedReadsAfterEndOfVideoReturnEmpty)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("repeated_eof.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        ASSERT_FALSE(reader.get_next_frame().empty());
    }

    EXPECT_TRUE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, SeekFrameReturnsValidFrame)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_video.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    cv::Mat frame = reader.seek_frame(2);

    EXPECT_FALSE(frame.empty());
    EXPECT_EQ(frame.cols, VIDEO_WIDTH);
    EXPECT_EQ(frame.rows, VIDEO_HEIGHT);
}

TEST(VideoReaderTest, SeekFrameAtBeginning)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_beginning.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_FALSE(reader.seek_frame(0).empty());
}

TEST(VideoReaderTest, SeekFrameAtLastPosition)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_last.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_FALSE(reader.seek_frame(VIDEO_FRAME_COUNT - 1).empty());
}

TEST(VideoReaderTest, SeekFrameBeyondVideoReturnsEmpty)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_beyond.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(VIDEO_FRAME_COUNT + 10).empty());
}

TEST(VideoReaderTest, SeekFrameNegativePosition)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_negative.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(-1).empty());
}

TEST(VideoReaderTest, SkipFrameAdvancesToNextFrame)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("skip_frame.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    reader.skip_frame();

    cv::Mat frame = reader.get_next_frame();

    EXPECT_FALSE(frame.empty());
    EXPECT_EQ(frame.cols, VIDEO_WIDTH);
    EXPECT_EQ(frame.rows, VIDEO_HEIGHT);
}

TEST(VideoReaderTest, MultipleSkipFramesDoNotCrash)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("multiple_skips.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_NO_THROW(reader.skip_frame());
    EXPECT_NO_THROW(reader.skip_frame());
    EXPECT_NO_THROW(reader.skip_frame());

    EXPECT_FALSE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, SkipFrameAtEndOfVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("skip_at_end.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        ASSERT_FALSE(reader.get_next_frame().empty());
    }

    EXPECT_NO_THROW(reader.skip_frame());
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, SeekAfterReadingFrames)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_after_reading.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    ASSERT_FALSE(reader.get_next_frame().empty());
    ASSERT_FALSE(reader.get_next_frame().empty());

    cv::Mat frame = reader.seek_frame(0);

    EXPECT_FALSE(frame.empty());
    EXPECT_EQ(frame.cols, VIDEO_WIDTH);
    EXPECT_EQ(frame.rows, VIDEO_HEIGHT);
}

TEST(VideoReaderTest, MetadataRemainsAvailableAfterReadingAllFrames)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("metadata_after_reading.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;
    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        ASSERT_FALSE(reader.get_next_frame().empty());
    }

    EXPECT_EQ(reader.get_total_frames(), VIDEO_FRAME_COUNT);
    EXPECT_NEAR(reader.get_fps(), VIDEO_FPS, 0.1);
    EXPECT_EQ(reader.get_video_width(), VIDEO_WIDTH);
    EXPECT_EQ(reader.get_video_height(), VIDEO_HEIGHT);
    EXPECT_TRUE(reader.is_loaded());
}

// ============================================================
// Reload and state transitions
// ============================================================

TEST(VideoReaderTest, FailedReloadResetsState)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString valid_path = temp_dir.filePath("valid.avi");
    ASSERT_TRUE(create_test_video(valid_path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(valid_path.toStdString()));
    ASSERT_TRUE(reader.is_loaded());

    EXPECT_FALSE(reader.load_video(
        temp_dir.filePath("missing.avi").toStdString()
    ));

    EXPECT_FALSE(reader.is_loaded());
    EXPECT_EQ(reader.get_total_frames(), 0);
    EXPECT_EQ(reader.get_video_width(), 0);
    EXPECT_EQ(reader.get_video_height(), 0);
    EXPECT_DOUBLE_EQ(reader.get_fps(), 0.0);
    EXPECT_DOUBLE_EQ(reader.get_total_time(), 0.0);
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, LoadVideoAfterFailedLoad)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString valid_path = temp_dir.filePath("valid.avi");
    ASSERT_TRUE(create_test_video(valid_path));

    VideoReader reader;

    EXPECT_FALSE(reader.load_video(
        temp_dir.filePath("missing.avi").toStdString()
    ));

    ASSERT_TRUE(reader.load_video(valid_path.toStdString()));

    EXPECT_TRUE(reader.is_loaded());
    EXPECT_FALSE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, LoadingSecondVideoReplacesFirst)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString first_path = temp_dir.filePath("first.avi");
    QString second_path = temp_dir.filePath("second.avi");

    ASSERT_TRUE(create_test_video(first_path, 5, 32, 24));
    ASSERT_TRUE(create_test_video(second_path, 3, 64, 48));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(first_path.toStdString()));
    ASSERT_EQ(reader.get_total_frames(), 5);

    ASSERT_TRUE(reader.load_video(second_path.toStdString()));

    EXPECT_TRUE(reader.is_loaded());
    EXPECT_EQ(reader.get_total_frames(), 3);
    EXPECT_EQ(reader.get_video_width(), 64);
    EXPECT_EQ(reader.get_video_height(), 48);

    cv::Mat frame = reader.get_next_frame();

    ASSERT_FALSE(frame.empty());
    EXPECT_EQ(frame.cols, 64);
    EXPECT_EQ(frame.rows, 48);
}

TEST(VideoReaderTest, ReloadingSameVideoResetsPosition)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("reload.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    ASSERT_FALSE(reader.get_next_frame().empty());
    ASSERT_FALSE(reader.get_next_frame().empty());

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    cv::Mat frame = reader.get_next_frame();

    ASSERT_FALSE(frame.empty());

    EXPECT_NEAR(cv::mean(frame)[0], 0.0, 5.0);
}

// ============================================================
// Extreme seek positions
// ============================================================

TEST(VideoReaderTest, SeekFrameIntMin)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("int_min.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(
        std::numeric_limits<int>::min()
    ).empty());
}

TEST(VideoReaderTest, SeekFrameIntMax)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("int_max.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(
        std::numeric_limits<int>::max()
    ).empty());
}

TEST(VideoReaderTest, SeekFrameExactlyAtEnd)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("exact_end.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(
        reader.get_total_frames()
    ).empty());
}

TEST(VideoReaderTest, InvalidSeekPreservesLoadedState)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("invalid_seek.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(-1).empty());

    EXPECT_TRUE(reader.is_loaded());
    EXPECT_EQ(reader.get_total_frames(), VIDEO_FRAME_COUNT);
}

TEST(VideoReaderTest, ReadAfterInvalidSeek)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("read_after_invalid_seek.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_TRUE(reader.seek_frame(-1).empty());

    cv::Mat frame = reader.get_next_frame();

    EXPECT_FALSE(frame.empty());
}

TEST(VideoReaderTest, SeekAfterEOFAllowsReadingAgain)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("seek_after_eof.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    for (int i = 0; i < VIDEO_FRAME_COUNT; ++i)
    {
        ASSERT_FALSE(reader.get_next_frame().empty());
    }

    ASSERT_TRUE(reader.get_next_frame().empty());

    EXPECT_FALSE(reader.seek_frame(0).empty());
}

// ============================================================
// Frame correctness
// ============================================================

TEST(VideoReaderTest, RepeatedSeekReturnsSameFrame)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("repeated_seek.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    cv::Mat first = reader.seek_frame(2);
    cv::Mat second = reader.seek_frame(2);

    ASSERT_FALSE(first.empty());
    ASSERT_FALSE(second.empty());

    EXPECT_EQ(cv::norm(first, second, cv::NORM_INF), 0.0);
}

TEST(VideoReaderTest, SkipFrameSkipsExactlyOneFrame)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("skip_exactly_one.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    reader.skip_frame();

    cv::Mat frame = reader.get_next_frame();

    ASSERT_FALSE(frame.empty());

    EXPECT_NEAR(cv::mean(frame)[0], 40.0, 10.0);
}

TEST(VideoReaderTest, PreviousFrameRemainsUnchangedAfterNextRead)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("previous_frame.avi");
    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    cv::Mat first = reader.get_next_frame();

    ASSERT_FALSE(first.empty());

    cv::Mat copy = first.clone();

    ASSERT_FALSE(reader.get_next_frame().empty());

    EXPECT_EQ(cv::norm(first, copy, cv::NORM_INF), 0.0);
}

// ============================================================
// Small videos and unusual dimensions
// ============================================================

TEST(VideoReaderTest, SingleFrameVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("single_frame.avi");

    ASSERT_TRUE(create_test_video(path, 1));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_EQ(reader.get_total_frames(), 1);
    EXPECT_FALSE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, TwoFrameVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("two_frames.avi");

    ASSERT_TRUE(create_test_video(path, 2));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_EQ(reader.get_total_frames(), 2);

    EXPECT_FALSE(reader.get_next_frame().empty());
    EXPECT_FALSE(reader.get_next_frame().empty());
    EXPECT_TRUE(reader.get_next_frame().empty());
}

TEST(VideoReaderTest, PortraitVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("portrait.avi");

    ASSERT_TRUE(create_test_video(path, 5, 24, 64));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_EQ(reader.get_video_width(), 24);
    EXPECT_EQ(reader.get_video_height(), 64);

    cv::Mat frame = reader.get_next_frame();

    ASSERT_FALSE(frame.empty());

    EXPECT_EQ(frame.cols, 24);
    EXPECT_EQ(frame.rows, 64);
}

TEST(VideoReaderTest, SquareVideo)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("square.avi");

    ASSERT_TRUE(create_test_video(path, 5, 64, 64));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_EQ(reader.get_video_width(), 64);
    EXPECT_EQ(reader.get_video_height(), 64);
}

// ============================================================
// Metadata edge cases
// ============================================================

TEST(VideoReaderTest, DifferentFPSAreReportedCorrectly)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("different_fps.avi");

    ASSERT_TRUE(create_test_video(path, 5, 32, 24, 25.0));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    EXPECT_NEAR(reader.get_fps(), 25.0, 0.1);
    EXPECT_NEAR(reader.get_total_time(), 0.2, 0.02);
}

TEST(VideoReaderTest, MetadataRemainsStableAfterSeek)
{
    QTemporaryDir temp_dir;
    ASSERT_TRUE(temp_dir.isValid());

    QString path = temp_dir.filePath("metadata_seek.avi");

    ASSERT_TRUE(create_test_video(path));

    VideoReader reader;

    ASSERT_TRUE(reader.load_video(path.toStdString()));

    const int frames = reader.get_total_frames();
    const double fps = reader.get_fps();
    const int width = reader.get_video_width();
    const int height = reader.get_video_height();

    ASSERT_FALSE(reader.seek_frame(3).empty());

    EXPECT_EQ(reader.get_total_frames(), frames);
    EXPECT_DOUBLE_EQ(reader.get_fps(), fps);
    EXPECT_EQ(reader.get_video_width(), width);
    EXPECT_EQ(reader.get_video_height(), height);
}
}
