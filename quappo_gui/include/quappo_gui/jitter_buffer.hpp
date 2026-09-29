#pragma once

#include <iostream>
#include <queue>
#include <thread>
#include <QObject>
#include <QImage>


struct VideoFrame{
    QImage frame;
    double playTime;
};

class JitterBuffer: public QObject{
    Q_OBJECT
    public:
        JitterBuffer();
        void pushFrame(const QImage& frame, double playTime);
        QImage popFrame();
        void startStopPlaying(bool state);
        void clearBuffer();
        size_t getFreeBufferSpace();

    signals:
        void showNextFrame(const QImage& frame);


    private:
        std::queue<VideoFrame> buffer_;
        size_t MAX_QUEUE_;

        std::chrono::time_point<std::chrono::steady_clock> nextPublishTime_;
        std::thread playbackThread_;
        std::chrono::time_point<std::chrono::steady_clock> startTimePlayback_;
        double firstTimeFrame_;

        bool sendDirect_;
        bool playbackState_;
        bool clearBuffer_;

        void startPlayback();

};
