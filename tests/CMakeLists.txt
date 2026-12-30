cmake_minimum_required(VERSION 3.21)
project(quappo_tests LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)
find_package(OpenCV REQUIRED)

# Hilfsfunktion spart Wiederholungen für MOC, UIC, RCC, Includes und Windows-DLLs
function(add_quappo_test TEST_NAME)
    add_executable(${TEST_NAME} ${ARGN})

    set_target_properties(${TEST_NAME} PROPERTIES
        AUTOMOC ON
        AUTOUIC ON
        AUTORCC ON
        AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/../ui"
    )

    target_include_directories(${TEST_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${OpenCV_INCLUDE_DIRS}
    )

    target_link_libraries(${TEST_NAME} PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Test
        ${OpenCV_LIBS}
        QRangeSlider
    )

    if(WIN32)
        add_custom_command(TARGET ${TEST_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:${TEST_NAME}>
                "$<TARGET_FILE_DIR:${TEST_NAME}>"
            COMMAND_EXPAND_LISTS
            VERBATIM
        )
    endif()

    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endfunction()



# --- 2. GuiMask Tests ---
add_quappo_test(test_gui_mask
    test_gui_mask.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/gui/gui_mask.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../ui/gui_mask.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/gui/gui_mask.hpp
)

# --- 3. Gui Tests ---
file(GLOB_RECURSE ALL_GUI_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/gui/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/gui/*.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../ui/*.ui
)

add_quappo_test(test_gui
    test_gui.cpp
    ${ALL_GUI_SOURCES}
)

qt_add_resources(test_gui "gui_styles"
    PREFIX "/styles"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/../resources/styles"
    FILES "${CMAKE_CURRENT_SOURCE_DIR}/../resources/styles/base.qss"
)

# --- 4. GuiTracker Tests ---
add_quappo_test(test_gui_tracker
    test_gui_tracker.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/gui/gui_tracker.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../ui/gui_tracker.ui
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/gui/gui_tracker.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/tracker/tracker_config.hpp
)
