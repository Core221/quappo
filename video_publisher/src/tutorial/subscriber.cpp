#include <iostream>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std::placeholders;


class Listener: public rclcpp::Node{
    public:
        Listener():Node("listener"){
            subscriber_ = this->create_subscription<std_msgs::msg::String>(
                "frame",
                10,
                std::bind(&Listener::callbackTopic, this, _1)
            );
        }
    private:
        rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber_;
        void callbackTopic(const std_msgs::msg::String::SharedPtr msg){
            std::cout << msg->data << std::endl;
        }
};


int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Listener>());
    rclcpp::shutdown();
    return 0;
}