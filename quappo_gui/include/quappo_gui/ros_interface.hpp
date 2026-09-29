#pragma once

#include <rclcpp/rclcpp.hpp>
#include <string>
#include <QObject>
#include <QImage>
#include <QFrame>

#include "cv_bridge/cv_bridge.hpp"
#include "quappo_gui/jitter_buffer.hpp"

#include "std_msgs/msg/float32.hpp"
#include "sensor_msgs/msg/image.hpp"

#include "quappo_msgs/msg/current_frame.hpp"
#include "quappo_msgs/msg/info.hpp"
#include "quappo_msgs/msg/state.hpp"

#include "quappo_msgs/srv/reset.hpp"
#include "quappo_msgs/srv/seek_frame.hpp"
#include "quappo_msgs/srv/set_playing.hpp"
#include "quappo_msgs/srv/set_speed.hpp"
#include "quappo_msgs/srv/set_video_path.hpp"




class RosInterface : public QObject, public rclcpp::Node{
    Q_OBJECT
    public:
        RosInterface();

        //Qt Functions: QT -> RosInterfface
        void requestReset();
        void requestSeekFrame(int64_t frame);
        void requestSetPlaying(bool playing);
        void requestSetSpeed(double speed);
        void requestVideoPath(std::string videoPath);

    signals:
        void currentFrameChanged(int64_t currentFrame, double currentTime);
        void infoChanged(int64_t totalFrames, double totalTime);
        void stateChanged(bool playbackState);
        void imageRawChanged(const QImage& image);

    private:
        JitterBuffer jitterBuffer_;

        rclcpp::Subscription<quappo_msgs::msg::CurrentFrame>::SharedPtr currentFrameSubscription_;
        rclcpp::Subscription<quappo_msgs::msg::Info>::SharedPtr infoSubscription_;
        rclcpp::Subscription<quappo_msgs::msg::State>::SharedPtr stateSubscription_;
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr imageRawSubscription_;

        rclcpp::Client<quappo_msgs::srv::Reset>::SharedPtr resetClient_;
        rclcpp::Client<quappo_msgs::srv::SeekFrame>::SharedPtr seekFrameClient_;
        rclcpp::Client<quappo_msgs::srv::SetPlaying>::SharedPtr setPlayingClient_;
        rclcpp::Client<quappo_msgs::srv::SetSpeed>::SharedPtr setSpeedClient_;
        rclcpp::Client<quappo_msgs::srv::SetVideoPath>::SharedPtr setVideoPathClient_;
        
        //Subscriber Functions
        void onCurrentFrameReceived(const quappo_msgs::msg::CurrentFrame::SharedPtr message);
        void onInfoReceived(const quappo_msgs::msg::Info::SharedPtr message);
        void onStateReceived(const quappo_msgs::msg::State::SharedPtr message);
        void onImageRawReceived(const sensor_msgs::msg::Image::SharedPtr message);

        //Qt Functions: RosInterface -> Qt
        void showNextFrame(const QImage& image);


};


        /*
        rclcpp::Publisher<quappo_msgs::msg::SetPlaying>::SharedPtr setPlayingPublisher_;
        rclcpp::Publisher<quappo_msgs::msg::SetReset>::SharedPtr setResetPublisher_;
        rclcpp::Publisher<quappo_msgs::msg::SkipToFrame>::SharedPtr setSkipToFramePublisher_;
        
        rclcpp::Subscription<quappo_msgs::msg::PlaybackState>::SharedPtr playbackStateSubscription_;
        rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr imageRawSubscription_;
        
        void onImageRawReceived(const sensor_msgs::msg::Image::SharedPtr message);
        void onPlaybackStateReceived(const quappo_msgs::msg::PlaybackState::SharedPtr message);
        void showNextFrame(const QImage& image);
        */
