#pragma once

#include <iostream>
#include <string>
#include <rclcpp/rclcpp.hpp>
#include <chrono>

#include <opencv2/opencv.hpp>
#include "cv_bridge/cv_bridge.hpp"

#include "quappo_msgs/msg/info.hpp"
#include "quappo_msgs/msg/state.hpp"
#include "quappo_msgs/msg/video_frame.hpp"

#include "quappo_msgs/srv/request_frames.hpp"
#include "quappo_msgs/srv/reset.hpp"
#include "quappo_msgs/srv/seek_frame.hpp"
#include "quappo_msgs/srv/set_playing.hpp"
#include "quappo_msgs/srv/set_speed.hpp"
#include "quappo_msgs/srv/set_video_path.hpp"




class VideoReader: public rclcpp::Node{
    public:
        VideoReader();
    private:
        rclcpp::Publisher<quappo_msgs::msg::Info>::SharedPtr infoPublisher_;
        rclcpp::Publisher<quappo_msgs::msg::State>::SharedPtr statePublisher_;
        rclcpp::Publisher<quappo_msgs::msg::VideoFrame>::SharedPtr videoFramePublisher_;

        rclcpp::Service<quappo_msgs::srv::RequestFrames>::SharedPtr requestFramesService_;
        rclcpp::Service<quappo_msgs::srv::Reset>::SharedPtr resetService_;
        rclcpp::Service<quappo_msgs::srv::SeekFrame>::SharedPtr seekFrameService_;
        rclcpp::Service<quappo_msgs::srv::SetPlaying>::SharedPtr setPlayingService_;
        rclcpp::Service<quappo_msgs::srv::SetSpeed>::SharedPtr setSpeedService_;
        rclcpp::Service<quappo_msgs::srv::SetVideoPath>::SharedPtr setVideoPathService_;

        cv::VideoCapture videoCapture_;
        std::string videoPath_;
        std::size_t currentFrame_ = 0;
        std::size_t totalFrames_ = 0;
        double fps_ = 0.0;
        int width_ = 0;
        int height_ = 0;
        bool videoLoaded_ = false;
        bool playing_ = false;
        double speed_ = 1.0;
        std::chrono::steady_clock::time_point nextFrameTime_{};
        std::chrono::duration<double> frameDuration_{0.0};
        uint64_t frameGeneration_ = 0;
        size_t additionalFrames_ = 0;

        rclcpp::TimerBase::SharedPtr playbackTimer_;

        void loadVideo(const std::string& path);
        void setCurrentFrame(std::size_t framePosition);
        void setSpeed(double speed);
        void setFrameGeneration(uint frameGeneration);

        void playbackTimerCallback();
        void publishFrame();
        void updateFrameTiming();

        void publishInfo();
        void publishState();

        void requestFramesCallback(const std::shared_ptr<quappo_msgs::srv::RequestFrames::Request> request, std::shared_ptr<quappo_msgs::srv::RequestFrames::Response> response);
        void resetCallback(const std::shared_ptr<quappo_msgs::srv::Reset::Request> request, std::shared_ptr<quappo_msgs::srv::Reset::Response> response);
        void seekFrameCallback(const std::shared_ptr<quappo_msgs::srv::SeekFrame::Request> request, std::shared_ptr<quappo_msgs::srv::SeekFrame::Response> response);
        void setPlayingCallback(const std::shared_ptr<quappo_msgs::srv::SetPlaying::Request> request, std::shared_ptr<quappo_msgs::srv::SetPlaying::Response> response);
        void setSpeedCallback(const std::shared_ptr<quappo_msgs::srv::SetSpeed::Request> request, std::shared_ptr<quappo_msgs::srv::SetSpeed::Response> response);
        void setVideoPathCallback(const std::shared_ptr<quappo_msgs::srv::SetVideoPath::Request> request, std::shared_ptr<quappo_msgs::srv::SetVideoPath::Response> response);



};