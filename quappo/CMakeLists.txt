cmake_minimum_required(VERSION 3.8)
project(quappo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)
find_package(OpenCV REQUIRED)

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
qt_add_resources(quappo_resources
    resources/resources.qrc
)

add_executable(quappo
  src/main.cpp
  src/video_player.cpp
  src/video_reader.cpp
  src/mask.cpp
  src/mask_creator.cpp
  src/dataset.cpp
  src/table.cpp
  src/sample.cpp
  src/dataset_io.cpp

  src/gui/gui.cpp
  src/gui/gui_main.cpp
  src/gui/gui_mask.cpp
  src/gui/range_slider.cpp
  src/gui/zoom_label.cpp
  src/gui/editable_header.cpp
  src/gui/splash_screen.cpp

  src/tracker/tracker.cpp
  src/tracker/tracker_worker.cpp
  src/tracker/simple_tracker.cpp

  include/quappo/main.hpp
  include/quappo/video_player.hpp
  include/quappo/video_reader.hpp
  include/quappo/mask.hpp
  include/quappo/mask_creator.hpp
  include/quappo/mask_config.hpp
  include/quappo/dataset.hpp
  include/quappo/table.hpp
  include/quappo/sample.hpp
  include/quappo/dataset_io.hpp

  include/quappo/gui/gui.hpp
  include/quappo/gui/gui_main.hpp
  include/quappo/gui/gui_mask.hpp
  include/quappo/gui/range_slider.hpp
  include/quappo/gui/zoom_label.hpp
  include/quappo/gui/editable_header.hpp
  include/quappo/gui/splash_screen.hpp

  include/quappo/tracker/tracker.hpp
  include/quappo/tracker/tracker_worker.hpp
  include/quappo/tracker/simple_tracker.hpp
  include/quappo/tracker/base_tracker.hpp

  ui/gui_main.ui
  ui/gui_mask.ui

  ${quappo_resources}
)

target_link_libraries(quappo
  Qt6::Core
  Qt6::Gui
  Qt6::Widgets
)




ament_target_dependencies(quappo
)
target_include_directories(quappo PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include/${PROJECT_NAME}>
)
target_compile_features(quappo PUBLIC cxx_std_17)

target_include_directories(quappo PRIVATE
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(quappo
  ${OpenCV_LIBS}
)

# ============================================================
# Installation
# ============================================================

install(TARGETS
  quappo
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
