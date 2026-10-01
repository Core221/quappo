#pragma once

#include <QMainWindow>
#include <QImage>
#include <QFileDialog>
#include <QDir>
#include <QFileInfoList>
#include <QElapsedTimer>
#include <string>

#include "quappo_gui/mask_settings_window.hpp"
#include "quappo_gui/ros_interface.hpp"


QT_BEGIN_NAMESPACE
namespace Ui {
    class MainWindow;
}
QT_END_NAMESPACE


class MainWindow : public QMainWindow{
    Q_OBJECT

    public:
        explicit MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

    signals:
        void resetClicked();
        void frameSeeked(int64_t frameNumber);
        void playPauseClicked(bool isPlaying);
        void speedClicked(double speed);
        void videoPathSelected(std::string videoPath);

    private:
        Ui::MainWindow *ui;
        MaskSettingsWindow *maskSettingsWindow;

        RosInterface rosInterface_;
        rclcpp::executors::SingleThreadedExecutor executor_;
        std::thread rosThread_;

        bool playbackState_;
        int64_t totalFrames_;
        double totalTime_;

        double currentTime_;
        int64_t currentFrame_;
        double currentSpeed_;
        int fpsFrameCount_ = 0;
        QElapsedTimer fpsTimer_;

        QString videoDirectory_;
        QString videoPath_;

    private slots:  //QT specific to call handler functions

        // Video selection
        void onVideoFolderEditChanged(const QString &text);
        void onBrowseButtonClicked();
        void onVideoComboBoxChanged(int index);
        void onAllVideosCheckboxChanged(int state);

        // Video controls
        void onResetButtonClicked();
        void onSkipBackwardButtonClicked();
        void onPreviousFrameButtonClicked();

        void onPlayPauseButtonClicked();
        void onNextFrameButtonClicked();
        void onSkipForwardButtonClicked();
        void onPlaybackSpeedComboBoxChanged(int index);
        void onPositionSliderChanged(int value);
        void onPositionSliderReleased();

        // Mask settings
        void onMaskSettingsButtonClicked();

        // CSV / table controls
        void onClearCsvButtonClicked();
        void onLoadCsvButtonClicked();
        void onSaveCsvButtonClicked();
        void onSkipToMissingFrameButtonClicked();

        // Tracker
        void onStartTrackerButtonClicked();
        void onTrackerComboBoxChanged(int index);
        void onTailEditChanged(const QString &text);
        void onShowAllButtonClicked();

        //RosInterface -> Qt
        void updateCurrentFrame(int64_t currentFrame, double currentTime);
        QString formatTime(double seconds);
        void updateInfo(int64_t totalFrames, double totalTime);
        void updateState(bool playbackState);
        void updateSpeed(double speed);
        void updateImageRaw(const QImage& image);

};
