#include <iostream>
#include <opencv2/opencv.hpp>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include "cv_bridge/cv_bridge.hpp"

class VideoReader: public rclcpp::Node{
    public:
        VideoReader():Node("video_reader"){
            publisher_ = this->create_publisher<sensor_msgs::msg::Image>(
                "video/raw_frames",
                10
            );

            cap_.open("/home/pudlowski/ros2_ws/src/test_videos/291_568.mp4");
            if (!cap_.isOpened()) {
                RCLCPP_ERROR(this->get_logger(), "Could not open video file!");
            }
            timer_ = this->create_wall_timer(
                std::chrono::milliseconds(33),
                std::bind(&VideoReader::timer_callback, this)
            );
        }
    private:
        rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer_;
        sensor_msgs::msg::Image::SharedPtr msg_;
        cv::VideoCapture cap_;

        void timer_callback(){
            cv::Mat frame;
            if (!cap_.read(frame)) {
                RCLCPP_ERROR(this->get_logger(), "Could not read frame!");
                return;
            }

            msg_ = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", frame).toImageMsg();
            publisher_->publish(*msg_);
        }

};

int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<VideoReader>());
    rclcpp::shutdown();
    return 0;
}