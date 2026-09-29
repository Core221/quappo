#include <cstdio>
#include "video_publisher/video_reader.hpp"

int main(int argc, char* argv[]){
    std::cout << "Video Reader started" << std::endl;
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<VideoReader>());
    rclcpp::shutdown();
    std::cout << "Video Publisher finished" << std::endl;
    return 0;
}