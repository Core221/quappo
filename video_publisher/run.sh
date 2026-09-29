#!/bin/bash
set -e
source ~/ros2_ws/install/setup.bash
ros2 run video_publisher video_reader
