cmake_minimum_required(VERSION 3.21)
project(quappo_tests LANGUAGES CXX)
enable_testing()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Test)



add_executable(test_range_slider
    test_range_slider.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/gui/range_slider.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/gui/range_slider_style.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/gui/range_slider.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/quappo/gui/range_slider_style.hpp
)

set_target_properties(test_range_slider PROPERTIES
    AUTOMOC ON
)

target_include_directories(test_range_slider PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)


target_link_libraries(test_range_slider PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Test
)

# Unter Windows die Qt-Test-DLLs ebenfalls neben die Test-Exe kopieren
if(WIN32)
    add_custom_command(TARGET test_range_slider POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:test_range_slider>
            "$<TARGET_FILE_DIR:test_range_slider>"
        COMMAND_EXPAND_LISTS
        VERBATIM
    )
endif()

add_test(NAME RangeSliderTests COMMAND test_range_slider)
