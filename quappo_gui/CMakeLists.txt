cmake_minimum_required(VERSION 3.8)
project(quappo_gui)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(quappo_msgs REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(cv_bridge REQUIRED)

# Qt soll automatisch MOC/UIC/RCC ausführen
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS
  ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

# ============================================================
# Qt GUI
# ============================================================

add_executable(main_window
  src/main.cpp
  src/main_window.cpp
  src/mask_settings_window.cpp
  src/ros_interface.cpp
  src/jitter_buffer.cpp

  include/quappo_gui/main_window.hpp
  include/quappo_gui/mask_settings_window.hpp
  include/quappo_gui/ros_interface.hpp
  include/quappo_gui/jitter_buffer.hpp
  
  ui/main_window.ui
  ui/mask_settings.ui
)
target_link_libraries(main_window
  Qt6::Core
  Qt6::Gui
  Qt6::Widgets
)
ament_target_dependencies(main_window
  rclcpp
  std_msgs
  sensor_msgs
  quappo_msgs
  cv_bridge
)
target_include_directories(main_window PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)
target_compile_features(main_window PUBLIC cxx_std_17)


# ============================================================
# Installation
# ============================================================

install(TARGETS
  main_window
  DESTINATION lib/${PROJECT_NAME}
)

# ============================================================
# Tests / Lint
# ============================================================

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
