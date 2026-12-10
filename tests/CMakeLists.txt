
add_executable(quappo_tests
    test_sample.cpp
    test_sample_edge_cases.cpp
    test_dataset.cpp
    test_dataset_io.cpp
    test_mask_creator.cpp
    test_mask.cpp
    test_simple_tracker.cpp
    test_video_reader.cpp
    test_video_player.cpp
    test_tracker_worker.cpp
    test_tracker.cpp
    test_table.cpp
    test_gui_widgets.cpp
    test_zoom_label.cpp
    test_gui.cpp
    test_gui_main.cpp
    test_gui_mask.cpp
    test_additional_coverage.cpp

    # Q_OBJECT headers for AUTOMOC
    ../include/quappo/video_player.hpp
    ../include/quappo/video_reader.hpp
    ../include/quappo/mask/mask.hpp
    ../include/quappo/table/table.hpp
    ../include/quappo/tracker/tracker.hpp
    ../include/quappo/tracker/tracker_worker.hpp
    ../include/quappo/gui/gui.hpp
    ../include/quappo/gui/gui_main.hpp
    ../include/quappo/gui/gui_mask.hpp
    ../include/quappo/gui/range_slider.hpp
    ../include/quappo/gui/zoom_label.hpp
    ../include/quappo/gui/editable_header.hpp
    ../include/quappo/gui/clickable_slider.hpp
    ../include/quappo/gui/video_label.hpp

    # Forms for AUTOUIC
    ../ui/gui_main.ui
    ../ui/gui_mask.ui

    # Table sources
    ../src/table/sample.cpp
    ../src/table/dataset.cpp
    ../src/table/dataset_io.cpp
    ../src/table/table.cpp

    # Mask sources
    ../src/mask/mask.cpp
    ../src/mask/mask_creator.cpp

    # Video sources
    ../src/video_reader.cpp
    ../src/video_player.cpp

    # Tracker sources
    ../src/tracker/simple_tracker.cpp
    ../src/tracker/tracker_worker.cpp
    ../src/tracker/tracker.cpp

    # GUI sources
    ../src/gui/gui.cpp
    ../src/gui/gui_main.cpp
    ../src/gui/gui_mask.cpp
    ../src/gui/range_slider.cpp
    ../src/gui/zoom_label.cpp
    ../src/gui/editable_header.cpp
    ../src/gui/clickable_slider.cpp
    ../src/gui/video_label.cpp
)

set_target_properties(quappo_tests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    AUTOMOC ON
    AUTOUIC ON
    AUTOUIC_SEARCH_PATHS "${CMAKE_CURRENT_SOURCE_DIR}/../ui"
)

target_include_directories(quappo_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(quappo_tests
    PRIVATE
        GTest::gtest_main
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        ${OpenCV_LIBS}
)

# --------------------------------------------------
# Dynamically determine Qt installation and plugin path
# --------------------------------------------------

get_target_property(QT6_QMAKE_EXECUTABLE Qt6::qmake IMPORTED_LOCATION)

if(NOT QT6_QMAKE_EXECUTABLE)
    find_program(QT6_QMAKE_EXECUTABLE
        NAMES qmake6 qmake
        HINTS
            "$ENV{QTDIR}/bin"
            "$ENV{MSYSTEM_PREFIX}/bin"
    )
endif()

if(QT6_QMAKE_EXECUTABLE)
    get_filename_component(QT6_BIN_DIR
        "${QT6_QMAKE_EXECUTABLE}" DIRECTORY
    )

    get_filename_component(QT6_PREFIX_DIR
        "${QT6_BIN_DIR}" DIRECTORY
    )

    set(QT6_PLATFORM_PLUGIN_DIR
        "${QT6_PREFIX_DIR}/share/qt6/plugins/platforms"
    )

    if(NOT EXISTS "${QT6_PLATFORM_PLUGIN_DIR}/qoffscreen.dll")
        message(WARNING
            "Qt offscreen plugin not found in: ${QT6_PLATFORM_PLUGIN_DIR}"
        )
    else()
        message(STATUS
            "Qt platform plugins: ${QT6_PLATFORM_PLUGIN_DIR}"
        )
    endif()
else()
    message(FATAL_ERROR "Could not determine Qt installation path.")
endif()

# --------------------------------------------------
# GoogleTest
# --------------------------------------------------

include(GoogleTest)

gtest_discover_tests(quappo_tests
    PROPERTIES
        ENVIRONMENT
            "QT_QPA_PLATFORM=offscreen;QT_QPA_PLATFORM_PLUGIN_PATH=${QT6_PLATFORM_PLUGIN_DIR}"
)
