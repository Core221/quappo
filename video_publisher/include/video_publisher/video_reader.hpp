#pragma once

#include <iostream>
#include <thread>
#include <string>
#include <rclcpp/rclcpp.hpp>

#include <opencv2/opencv.hpp>
#include "cv_bridge/cv_bridge.hpp"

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

#include <chrono>

class VideoReader: public rclcpp::Node{
    public:
        VideoReader();
    private:
        rclcpp::Publisher<quappo_msgs::msg::CurrentFrame>::SharedPtr currentFramePublisher_;
        rclcpp::Publisher<quappo_msgs::msg::Info>::SharedPtr infoPublisher_;
        rclcpp::Publisher<quappo_msgs::msg::State>::SharedPtr statePublisher_;
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr imageRawPublisher_;

        rclcpp::Service<quappo_msgs::srv::Reset>::SharedPtr resetService_;
        rclcpp::Service<quappo_msgs::srv::SeekFrame>::SharedPtr seekFrameService_;
        rclcpp::Service<quappo_msgs::srv::SetPlaying>::SharedPtr setPlayingService_;
        rclcpp::Service<quappo_msgs::srv::SetSpeed>::SharedPtr setSpeedService_;
        rclcpp::Service<quappo_msgs::srv::SetVideoPath>::SharedPtr setVideoPathService_;

        sensor_msgs::msg::Image::SharedPtr msg_;
        cv::VideoCapture cap_;

        rclcpp::TimerBase::SharedPtr timer_;
        std::chrono::steady_clock::time_point last_time_;
        std::chrono::time_point<std::chrono::steady_clock> startTimePlayback_;
        std::chrono::time_point<std::chrono::steady_clock> nextPublishTime_;
        
        std::thread playbackThread_;
        
        bool playbackState_;
        double fps_;
        size_t currentFrame_;
        double currentSpeed_;
        int64_t totalFrames_;
        double totalTime_;
        bool frameSeeked_;
        int64_t sendAdditionalFrames_;

        void loadVideo(std::string path);
        void setCurrentFrame(size_t framePosition);
        void setSpeed(double speed);

        void publishFrame();
        void publishFrames();
        void publishCurrentFrame();
        void publishInfo();
        void publishState();

        void resetCallback(const std::shared_ptr<quappo_msgs::srv::Reset::Request> request, std::shared_ptr<quappo_msgs::srv::Reset::Response> response);
        void seekFrameCallback(const std::shared_ptr<quappo_msgs::srv::SeekFrame::Request> request, std::shared_ptr<quappo_msgs::srv::SeekFrame::Response> response);
        void setPlayingCallback(const std::shared_ptr<quappo_msgs::srv::SetPlaying::Request> request, std::shared_ptr<quappo_msgs::srv::SetPlaying::Response> response);
        void setSpeedCallback(const std::shared_ptr<quappo_msgs::srv::SetSpeed::Request> request, std::shared_ptr<quappo_msgs::srv::SetSpeed::Response> response);
        void setVideoPathCallback(const std::shared_ptr<quappo_msgs::srv::SetVideoPath::Request> request, std::shared_ptr<quappo_msgs::srv::SetVideoPath::Response> response);



};