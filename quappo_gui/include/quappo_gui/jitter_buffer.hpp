#pragma once

#include <QObject>
#include <QImage>

#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <mutex>
#include <queue>
#include <thread>
#include <iostream>

struct VideoFrame {
    QImage frame;
    int frameNumber;
    double playTime;
    uint64_t frameGeneration;
};

class JitterBuffer : public QObject {
    Q_OBJECT

    public:
        explicit JitterBuffer(QObject* parent = nullptr);
        ~JitterBuffer();

        void pushFrame(QImage frame, int frameNumber, double playTime, uint64_t frameGeneration);
        void setSpeed(double speed);
        void startStopPlaying(bool state);
        void clearBuffer();
        void setFrameGeneration(uint64_t frameGeneration);

    signals:
        void showNextFrame(const QImage& frame, int frameNumber, double playTime);
        void requestAdditionalFrames(int64_t additionalFrames);

    private:
        void startPlayback();
        void discardOldGenerationFrames();

        static constexpr size_t MAX_QUEUE = 50;

        std::queue<VideoFrame> buffer_;

        mutable std::mutex mutex_;
        std::condition_variable condition_;

        std::thread playbackThread_;

        bool playbackState_ = false;
        double speed_ = 1.0;

        uint64_t frameGeneration_ = 0;
        bool hasFirstTimeFrame_ = false;

        std::chrono::steady_clock::time_point startTimePlayback_;
        double firstTimeFrame_ = 0.0;
};
