#!/bin/bash

set -e
cd ~/ros2_ws/
rm -rf ~/ros2_ws/build/quappo_action_interfaces ~/ros2_ws/install/quappo_action_interfaces
unset AMENT_PREFIX_PATH
unset CMAKE_PREFIX_PATH
source /opt/ros/jazzy/setup.bash
colcon build --packages-select quappo_action_interfaces
source ~/ros2_ws/install/setup.bash
