#include <iostream>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

class Publisher: public rclcpp::Node{
    public:
        Publisher():Node("publisher"), count_(0){
            publisher_ = this-> create_publisher<std_msgs::msg::String>(
                "frame",
                10
            );
            timer_ = this-> create_wall_timer(
                std::chrono::milliseconds(500),
                std::bind(&Publisher::timer_callback, this)
            );

        }
    private:
        rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
        rclcpp::TimerBase::SharedPtr timer_;
        size_t count_;

        void timer_callback(){
            auto msg = std_msgs::msg::String();
            msg.data = "Hi";
            publisher_->publish(msg);
            count_++;
        }
};


int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Publisher>());
    rclcpp::shutdown();
    return 0;
}