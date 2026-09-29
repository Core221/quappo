cmake_minimum_required(VERSION 3.8)
project(video_publisher)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(OpenCV REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(quappo_msgs REQUIRED)


add_executable(video_reader 
  src/main.cpp
  src/video_reader.cpp

  include/video_publisher/video_reader.hpp
)


ament_target_dependencies(video_reader 
  rclcpp 
  std_msgs 
  sensor_msgs 
  cv_bridge
  quappo_msgs
)

target_include_directories(video_reader PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>)

target_include_directories(video_reader PRIVATE
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(video_reader
  ${OpenCV_LIBS}
)


install(TARGETS 
  video_reader
  DESTINATION lib/${PROJECT_NAME})




if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
