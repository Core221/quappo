#include <gtest/gtest.h>

#include <QApplication>
#include <QImage>
#include <QKeyEvent>

#include <memory>

#include "quappo/gui/gui_main.hpp"

namespace
{
    class QtEnvironment : public ::testing::Environment
    {
    public:
        void SetUp() override
        {
            if (QApplication::instance() == nullptr)
            {
                static int argc = 1;
                static char app_name[] = "quappo_tests";
                static char* argv[] = { app_name, nullptr };

                // QApplication bleibt während des gesamten
                // Testprozesses bestehen.
                app_ = new QApplication(argc, argv);
            }
        }

    private:
        QApplication* app_ = nullptr;
    };

    ::testing::Environment* const qt_environment =
        ::testing::AddGlobalTestEnvironment(new QtEnvironment());
}


class GuiMainTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        window = std::make_unique<GuiMain>();
    }

    void TearDown() override
    {
        window.reset();
    }

    std::unique_ptr<GuiMain> window;
};


// ==================================================
// Construction
// ==================================================

TEST_F(GuiMainTest, Construction)
{
    ASSERT_NE(window.get(), nullptr);
}

TEST_F(GuiMainTest, CanShowAndHide)
{
    window->show();
    EXPECT_TRUE(window->isVisible());

    window->hide();
    EXPECT_FALSE(window->isVisible());
}


// ==================================================
// Frame and time updates
// ==================================================

TEST_F(GuiMainTest, CurrentFrameChangedDoesNotCrashWithoutModel)
{
    EXPECT_NO_THROW(window->on_current_frame_changed(10));
}

TEST_F(GuiMainTest, CurrentTimeChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_current_time_changed(125.0));
}

TEST_F(GuiMainTest, TotalTimeChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_total_time_changed(180.0));
}

TEST_F(GuiMainTest, TotalFramesChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_total_frames_changed(100));
}

TEST_F(GuiMainTest, NegativeCurrentFrameDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_current_frame_changed(-1));
}


// ==================================================
// Video and mask frames
// ==================================================

TEST_F(GuiMainTest, VideoFrameReadyDoesNotCrash)
{
    QImage image(100, 100, QImage::Format_RGB32);
    image.fill(Qt::red);

    EXPECT_NO_THROW(window->on_video_frame_ready(image));
}

TEST_F(GuiMainTest, MaskFrameReadyDoesNotCrash)
{
    QImage image(100, 100, QImage::Format_Grayscale8);
    image.fill(Qt::white);

    EXPECT_NO_THROW(window->on_mask_frame_ready(image));
}


// ==================================================
// Tracker
// ==================================================

TEST_F(GuiMainTest, TrackerProgressChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_tracker_progress_changed(50));
}

TEST_F(GuiMainTest, TrackerProgressCanReachBoundaries)
{
    EXPECT_NO_THROW(window->on_tracker_progress_changed(0));
    EXPECT_NO_THROW(window->on_tracker_progress_changed(100));
}

TEST_F(GuiMainTest, TrackerStateChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_tracker_state_changed(true));
    EXPECT_NO_THROW(window->on_tracker_state_changed(false));
}

TEST_F(GuiMainTest, TailChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_tail_changed(20));
}

TEST_F(GuiMainTest, MissingDataCountChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_missing_data_count_changed(10));
    EXPECT_NO_THROW(window->on_missing_data_count_changed(0));
}


// ==================================================
// Video player state
// ==================================================

TEST_F(GuiMainTest, VideoPlayerStateChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_video_player_state_changed(true));
    EXPECT_NO_THROW(window->on_video_player_state_changed(false));
}


// ==================================================
// CSV status
// ==================================================

TEST_F(GuiMainTest, SaveCsvStatusChangedDoesNotCrash)
{
    EXPECT_NO_THROW(window->on_save_csv_status_changed(true));
    EXPECT_NO_THROW(window->on_save_csv_status_changed(false));
}


// ==================================================
// Table operations
// ==================================================

TEST_F(GuiMainTest, SkipToMissingFrameDoesNothingWithoutModel)
{
    EXPECT_NO_THROW(
        window->on_skip_to_missing_frame("sample-1", 10)
    );
}

TEST_F(GuiMainTest, CloseDoesNotCrash)
{
    EXPECT_NO_THROW(window->close());
}


// ==================================================
// Keyboard events
// ==================================================

TEST_F(GuiMainTest, SpaceKeyDoesNotCrash)
{
    QKeyEvent event(
        QEvent::KeyPress,
        Qt::Key_Space,
        Qt::NoModifier
    );

    EXPECT_NO_THROW(
        QApplication::sendEvent(window.get(), &event)
    );
}

TEST_F(GuiMainTest, DeleteKeyDoesNotCrashWithoutSelection)
{
    QKeyEvent event(
        QEvent::KeyPress,
        Qt::Key_Delete,
        Qt::NoModifier
    );

    EXPECT_NO_THROW(
        QApplication::sendEvent(window.get(), &event)
    );
}
