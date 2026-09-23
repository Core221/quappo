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

add_executable(main src/main.cpp)
add_executable(video_reader src/video_reader.cpp)
add_executable(publisher src/tutorial/publisher.cpp)
add_executable(listener src/tutorial/subscriber.cpp)


ament_target_dependencies(listener rclcpp std_msgs)
ament_target_dependencies(publisher rclcpp std_msgs)
ament_target_dependencies(video_reader rclcpp std_msgs sensor_msgs cv_bridge)

target_include_directories(main PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>)

target_include_directories(video_reader PRIVATE
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(video_reader
  ${OpenCV_LIBS}
)


target_compile_features(main PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17


install(TARGETS 
  main
  video_reader
  listener
  publisher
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
