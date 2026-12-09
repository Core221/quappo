#include <gtest/gtest.h>

#include <QTemporaryDir>

#include <opencv2/opencv.hpp>

#include <atomic>
#include <chrono>
#include <cmath>
#include <mutex>
#include <thread>
#include <vector>

#include "quappo/tracker/tracker_worker.hpp"

namespace
{

constexpr int TEST_VIDEO_FRAMES = 10;
constexpr int TEST_VIDEO_WIDTH = 64;
constexpr int TEST_VIDEO_HEIGHT = 48;
constexpr double TEST_VIDEO_FPS = 20.0;

bool create_test_video(const QString& path, int frame_count = TEST_VIDEO_FRAMES)
{
    cv::VideoWriter writer(
        path.toStdString(),
        cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
        TEST_VIDEO_FPS,
        cv::Size(TEST_VIDEO_WIDTH, TEST_VIDEO_HEIGHT)
    );

    if (!writer.isOpened())
    {
        return false;
    }

    for (int i = 0; i < frame_count; ++i)
    {
        cv::Mat frame(
            TEST_VIDEO_HEIGHT,
            TEST_VIDEO_WIDTH,
            CV_8UC3,
            cv::Scalar(i * 20, i * 20, i * 20)
        );

        writer.write(frame);
    }

    writer.release();
    return true;
}

template<typename Predicate>
bool wait_until(Predicate predicate, int timeout_ms = 3000)
{
    const auto deadline =
        std::chrono::steady_clock::now() +
        std::chrono::milliseconds(timeout_ms);

    while (std::chrono::steady_clock::now() < deadline)
    {
        if (predicate())
        {
            return true;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(2)
        );
    }

    return predicate();
}

class TestTracker : public BaseTracker
{
public:

    explicit TestTracker(int delay_ms = 0)
        : delay_ms_(delay_ms)
    {
    }

    std::map<std::string, cv::Point2f> track(
        const cv::Mat& video_frame,
        size_t current_position,
        const Dataset& dataset) override
    {
        if (delay_ms_ > 0)
        {
            std::this_thread::sleep_for(
                std::chrono::milliseconds(delay_ms_)
            );
        }

        calls_++;

        {
            std::lock_guard<std::mutex> lock(mutex_);
            frames_.push_back(current_position);
        }

        EXPECT_FALSE(video_frame.empty());

        return {
            {"A", cv::Point2f(
                static_cast<float>(current_position),
                20.0f
            )}
        };
    }

    int get_calls() const
    {
        return calls_.load();
    }

    std::vector<size_t> get_frames() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return frames_;
    }

private:

    int delay_ms_;
    std::atomic<int> calls_{0};

    mutable std::mutex mutex_;
    std::vector<size_t> frames_;
};

} // namespace


TEST(TrackerWorkerTest, InitialState)
{
    TrackerWorker worker("video.mp4");

    EXPECT_EQ(worker.get_video_path(), "video.mp4");
    EXPECT_FALSE(worker.is_running());
    EXPECT_EQ(worker.get_current_frame(), 0u);
    EXPECT_FLOAT_EQ(worker.get_progress(), 0.0f);
}

TEST(TrackerWorkerTest, SetBasicState)
{
    TrackerWorker worker("first.mp4");

    worker.set_video_path("second.mp4");
    worker.set_current_frame(12);
    worker.set_progress(0.75f);

    Dataset dataset("dataset", 3);
    worker.set_dataset(dataset);

    EXPECT_EQ(worker.get_video_path(), "second.mp4");
    EXPECT_EQ(worker.get_current_frame(), 12u);
    EXPECT_FLOAT_EQ(worker.get_progress(), 0.75f);
    EXPECT_EQ(worker.get_dataset().get_id(), "dataset");
}


TEST(TrackerWorkerTest, ProcessesAllVideoFramesAndEmitsResults)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("tracking.avi");

    ASSERT_TRUE(create_test_video(path));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>();
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    std::mutex mutex;

    std::vector<int> received_frames;
    std::vector<float> received_progress;
    std::vector<std::string> received_video_ids;

    QObject::connect(
        &worker,
        &TrackerWorker::coordinate_ready,
        [&mutex, &received_frames, &received_video_ids](
            const std::string& video_id,
            int frame,
            const std::map<std::string, cv::Point2f>& coordinates)
        {
            std::lock_guard<std::mutex> lock(mutex);

            received_frames.push_back(frame);
            received_video_ids.push_back(video_id);

            EXPECT_TRUE(coordinates.count("A"));
        }
    );

    QObject::connect(
        &worker,
        &TrackerWorker::progress_changed,
        [&mutex, &received_progress](
            const std::string&,
            float progress)
        {
            std::lock_guard<std::mutex> lock(mutex);
            received_progress.push_back(progress);
        }
    );

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_EQ(tracker_ptr->get_calls(), TEST_VIDEO_FRAMES);

    EXPECT_EQ(
        worker.get_current_frame(),
        TEST_VIDEO_FRAMES
    );

    EXPECT_FLOAT_EQ(worker.get_progress(), 1.0f);

    const auto tracked_frames = tracker_ptr->get_frames();

    ASSERT_EQ(tracked_frames.size(), TEST_VIDEO_FRAMES);

    for (int i = 0; i < TEST_VIDEO_FRAMES; ++i)
    {
        EXPECT_EQ(tracked_frames[i], static_cast<size_t>(i));
    }

    {
        std::lock_guard<std::mutex> lock(mutex);

        ASSERT_EQ(received_frames.size(), TEST_VIDEO_FRAMES);
        ASSERT_EQ(received_progress.size(), TEST_VIDEO_FRAMES);

        EXPECT_FLOAT_EQ(received_progress.front(), 0.1f);
        EXPECT_FLOAT_EQ(received_progress.back(), 1.0f);

        for (std::size_t i = 1; i < received_progress.size(); ++i)
        {
            EXPECT_GE(
                received_progress[i],
                received_progress[i - 1]
            );
        }

        for (int i = 0; i < TEST_VIDEO_FRAMES; ++i)
        {
            EXPECT_EQ(received_frames[i], i);
            EXPECT_EQ(
                received_video_ids[i],
                path.toStdString()
            );
        }
    }

    EXPECT_FALSE(worker.is_running());
}

TEST(TrackerWorkerTest, StopInterruptsRunningTracking)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("long_tracking.avi");

    ASSERT_TRUE(create_test_video(path, 100));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>(20);
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    worker.start();

    ASSERT_TRUE(wait_until([tracker_ptr]()
    {
        return tracker_ptr->get_calls() >= 2;
    }));

    EXPECT_TRUE(worker.is_running());

    worker.stop();

    EXPECT_FALSE(worker.is_running());

    EXPECT_GT(tracker_ptr->get_calls(), 0);
    EXPECT_LT(tracker_ptr->get_calls(), 100);

    EXPECT_GE(worker.get_current_frame(), 2u);
    EXPECT_LT(worker.get_current_frame(), 100u);
}

TEST(TrackerWorkerTest, InvalidVideoStopsWorkerWithoutTracking)
{
    TrackerWorker worker(
        "/definitely/missing/quappo_video.avi"
    );

    auto tracker = std::make_unique<TestTracker>();
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_FALSE(worker.is_running());

    EXPECT_EQ(tracker_ptr->get_calls(), 0);

    EXPECT_FLOAT_EQ(worker.get_progress(), 0.0f);

    EXPECT_EQ(worker.get_current_frame(), 0u);
}

TEST(TrackerWorkerTest, WorkerCanProcessMultipleVideosSequentially)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString first_path =
        dir.filePath("first_video.avi");

    const QString second_path =
        dir.filePath("second_video.avi");

    ASSERT_TRUE(create_test_video(first_path, 6));
    ASSERT_TRUE(create_test_video(second_path, 6));

    TrackerWorker worker(first_path.toStdString());

    auto tracker = std::make_unique<TestTracker>();
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    // First video
    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_EQ(tracker_ptr->get_calls(), 6);
    EXPECT_EQ(worker.get_current_frame(), 6u);

    // Prepare second video
    worker.set_video_path(second_path.toStdString());
    worker.set_current_frame(0);
    worker.set_progress(0.0f);

    // Second video
    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_EQ(tracker_ptr->get_calls(), 12);
    EXPECT_EQ(worker.get_current_frame(), 6u);

    EXPECT_FLOAT_EQ(worker.get_progress(), 1.0f);

    const auto frames = tracker_ptr->get_frames();

    ASSERT_EQ(frames.size(), 12u);

    for (int i = 0; i < 6; ++i)
    {
        EXPECT_EQ(frames[i], static_cast<size_t>(i));
        EXPECT_EQ(frames[i + 6], static_cast<size_t>(i));
    }
}

TEST(TrackerWorkerTest, TrackingContinuesFromConfiguredFrame)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("resume.avi");

    ASSERT_TRUE(create_test_video(path, 10));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>();
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    worker.set_current_frame(5);

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_EQ(tracker_ptr->get_calls(), 5);
    EXPECT_EQ(worker.get_current_frame(), 10u);

    const auto frames = tracker_ptr->get_frames();

    ASSERT_EQ(frames.size(), 5u);

    for (int i = 0; i < 5; ++i)
    {
        EXPECT_EQ(frames[i], static_cast<size_t>(i + 5));
    }
}


TEST(TrackerWorkerTest, DestructionDuringTrackingStopsThreadSafely)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("destruction_test.avi");

    ASSERT_TRUE(create_test_video(path, 100));

    std::atomic<bool> tracking_started{false};
    std::atomic<int> tracking_calls{0};

    {
        auto worker = std::make_unique<TrackerWorker>(
            path.toStdString()
        );

        class SlowTracker : public BaseTracker
        {
        public:
            SlowTracker(
                std::atomic<bool>& started,
                std::atomic<int>& calls
            )
                : started_(started),
                  calls_(calls)
            {
            }

            std::map<std::string, cv::Point2f> track(
                const cv::Mat& frame,
                size_t current_position,
                const Dataset& dataset) override
            {
                started_ = true;
                ++calls_;

                std::this_thread::sleep_for(
                    std::chrono::milliseconds(50)
                );

                return {
                    {"A", cv::Point2f(
                        static_cast<float>(current_position),
                        20.0f
                    )}
                };
            }

        private:
            std::atomic<bool>& started_;
            std::atomic<int>& calls_;
        };

        worker->set_tracker(
            std::make_unique<SlowTracker>(
                tracking_started,
                tracking_calls
            )
        );

        worker->start();

        // Wait until track() is actually running.
        ASSERT_TRUE(wait_until([&tracking_started]()
        {
            return tracking_started.load();
        }));

        EXPECT_TRUE(worker->is_running());

        // Worker is destroyed while tracking is active.
        worker.reset();
    }

    // Destruction must wait for the active tracking call.
    EXPECT_FALSE(tracking_started.load() == false);
    EXPECT_GE(tracking_calls.load(), 1);
}
TEST(TrackerWorkerTest, StopBeforeStartDoesNotCrash)
{
    TrackerWorker worker("unused.avi");

    EXPECT_NO_THROW(worker.stop());
    EXPECT_FALSE(worker.is_running());
}
TEST(TrackerWorkerTest, MultipleStopCallsAreSafe)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("multiple_stop.avi");
    ASSERT_TRUE(create_test_video(path, 20));

    TrackerWorker worker(path.toStdString());

    worker.set_tracker(std::make_unique<TestTracker>(10));

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return worker.is_running();
    }));

    EXPECT_NO_THROW(worker.stop());
    EXPECT_NO_THROW(worker.stop());
    EXPECT_NO_THROW(worker.stop());

    EXPECT_FALSE(worker.is_running());
}
TEST(TrackerWorkerTest, StartingWhileRunningDoesNotCreateSecondThread)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("double_start.avi");
    ASSERT_TRUE(create_test_video(path, 30));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>(20);
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));

    worker.start();

    ASSERT_TRUE(wait_until([&tracker_ptr]()
    {
        return tracker_ptr->get_calls() >= 1;
    }));

    worker.start();

    EXPECT_TRUE(worker.is_running());

    worker.stop();

    EXPECT_LT(tracker_ptr->get_calls(), 30);
}
TEST(TrackerWorkerTest, StartBeyondVideoLengthDoesNotTrack)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("invalid_start.avi");
    ASSERT_TRUE(create_test_video(path, 10));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>();
    TestTracker* tracker_ptr = tracker.get();

    worker.set_tracker(std::move(tracker));
    worker.set_current_frame(100);

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    worker.stop();

    EXPECT_EQ(tracker_ptr->get_calls(), 0);
    EXPECT_EQ(worker.get_current_frame(), 100u);
}
TEST(TrackerWorkerTest, ImmediateStopAfterStartIsSafe)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("immediate_stop.avi");
    ASSERT_TRUE(create_test_video(path, 100));

    TrackerWorker worker(path.toStdString());

    auto tracker = std::make_unique<TestTracker>(10);
    worker.set_tracker(std::move(tracker));

    worker.start();
    worker.stop();

    EXPECT_FALSE(worker.is_running());
}
TEST(TrackerWorkerTest, DatasetCannotBeChangedWhileRunning)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("dataset_lock.avi");
    ASSERT_TRUE(create_test_video(path, 50));

    TrackerWorker worker(path.toStdString());

    worker.set_tracker(std::make_unique<TestTracker>(20));

    Dataset original;
    original.add_sample("A");

    worker.set_dataset(original);
    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return worker.is_running();
    }));

    Dataset replacement;
    replacement.add_sample("B");

    worker.set_dataset(replacement);

    EXPECT_TRUE(worker.get_dataset().sample_id_exist("A"));
    EXPECT_FALSE(worker.get_dataset().sample_id_exist("B"));

    worker.stop();
}
TEST(TrackerWorkerTest, VideoPathCannotBeChangedWhileRunning)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("video_lock.avi");
    ASSERT_TRUE(create_test_video(path, 50));

    TrackerWorker worker(path.toStdString());

    worker.set_tracker(std::make_unique<TestTracker>(20));
    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return worker.is_running();
    }));

    worker.set_video_path("another_video.avi");

    EXPECT_EQ(worker.get_video_path(), path.toStdString());

    worker.stop();
}
TEST(TrackerWorkerTest, FramePositionCannotBeChangedWhileRunning)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("frame_lock.avi");
    ASSERT_TRUE(create_test_video(path, 50));

    TrackerWorker worker(path.toStdString());

    worker.set_tracker(std::make_unique<TestTracker>(20));
    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return worker.get_current_frame() >= 2;
    }));

    const size_t current = worker.get_current_frame();

    worker.set_current_frame(40);

    EXPECT_EQ(worker.get_current_frame(), current);

    worker.stop();
}
TEST(TrackerWorkerTest, RestartAfterFinishedTrackingDoesNotCrash)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("restart.avi");
    ASSERT_TRUE(create_test_video(path, 10));

    TrackerWorker worker(path.toStdString());
    worker.set_tracker(std::make_unique<TestTracker>());

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    EXPECT_EQ(worker.get_current_frame(), 10u);

    // Zweiter Start am Videoende
    EXPECT_NO_THROW(worker.start());

    EXPECT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    EXPECT_EQ(worker.get_current_frame(), 10u);
}
TEST(TrackerWorkerTest, StartWithoutTrackerDoesNotCrash)
{
    TrackerWorker worker("unused.avi");

    EXPECT_NO_THROW(worker.start());

    EXPECT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    EXPECT_FLOAT_EQ(worker.get_progress(), 0.0f);
}
TEST(TrackerWorkerTest, ProgressReachesOneAfterCompletion)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("progress.avi");
    ASSERT_TRUE(create_test_video(path, 10));

    TrackerWorker worker(path.toStdString());
    worker.set_tracker(std::make_unique<TestTracker>());

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return !worker.is_running();
    }));

    EXPECT_FLOAT_EQ(worker.get_progress(), 1.0f);
}
TEST(TrackerWorkerTest, RestartAfterStoppedTrackingContinuesFromCurrentFrame)
{
    QTemporaryDir dir;
    ASSERT_TRUE(dir.isValid());

    const QString path = dir.filePath("resume.avi");
    ASSERT_TRUE(create_test_video(path, 100));

    TrackerWorker worker(path.toStdString());

    worker.set_tracker(std::make_unique<TestTracker>(10));

    worker.start();

    ASSERT_TRUE(wait_until([&worker]()
    {
        return worker.get_current_frame() >= 5;
    }));

    worker.stop();

    const size_t stopped_frame = worker.get_current_frame();

    ASSERT_GT(stopped_frame, 0u);
    ASSERT_LT(stopped_frame, 100u);

    worker.start();

    ASSERT_TRUE(wait_until([&worker, stopped_frame]()
    {
        return worker.get_current_frame() > stopped_frame;
    }));

    EXPECT_GT(worker.get_current_frame(), stopped_frame);

    worker.stop();
}