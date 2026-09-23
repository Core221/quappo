#!/bin/bash

set -e
cd ~/ros2_ws/
rm -rf ~/ros2_ws/build/quappo_gui ~/ros2_ws/install/quappo_gui
unset AMENT_PREFIX_PATH
unset CMAKE_PREFIX_PATH
source /opt/ros/jazzy/setup.bash
colcon build --packages-select quappo_gui
source ~/ros2_ws/install/setup.bash
