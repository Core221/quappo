#!/bin/bash

set -e
cd ~/ros2_ws/
rm -rf ~/ros2_ws/build/video_publisher ~/ros2_ws/install/video_publisher

unset AMENT_PREFIX_PATH
unset CMAKE_PREFIX_PATH
source /opt/ros/jazzy/setup.bash
colcon build --packages-select video_publisher
source ~/ros2_ws/install/setup.bash
