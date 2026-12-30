
cmake_minimum_required(VERSION 3.21)

project(quappo VERSION 1.0 LANGUAGES CXX)
include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ausführbare Datei immer nach build/bin schreiben
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

set(CMAKE_AUTOUIC_SEARCH_PATHS
  ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Multimedia MultimediaWidgets Svg)
find_package(OpenCV 5 REQUIRED)

include(FetchContent)
set(QRANGESLIDER_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(QRANGESLIDER_BUILD_TESTS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    QRangeSlider
    GIT_REPOSITORY https://github.com/Core221/QRangeSlider
    GIT_TAG        main
)
FetchContent_MakeAvailable(QRangeSlider)


# Quelldateien: bei Bedarf ergänzen
set(PROJECT_SOURCES
    src/main.cpp
    src/video_player.cpp
    src/video_reader.cpp
    
    src/mask/mask.cpp
    src/mask/mask_creator.cpp

    src/table/dataset.cpp
    src/table/table.cpp
    src/table/sample.cpp
    src/table/dataset_io.cpp
    src/table/dataset_manager.cpp

    src/gui/gui.cpp
    src/gui/gui_main.cpp
    src/gui/gui_mask.cpp
    src/gui/gui_tracker.cpp
    src/gui/zoom_label.cpp
    src/gui/editable_header.cpp
    src/gui/splash_screen.cpp
    src/gui/clickable_slider.cpp
    src/gui/video_label.cpp
    src/gui/current_frame_delegate.cpp

    src/tracker/tracker.cpp
    src/tracker/tracker_worker.cpp
    src/tracker/simple_tracker.cpp
)
set(PROJECT_HEADER
    include/quappo/main.hpp
    include/quappo/video_player.hpp
    include/quappo/video_reader.hpp
    include/quappo/mask/mask.hpp
    include/quappo/mask/mask_creator.hpp
    include/quappo/mask/mask_config.hpp

    include/quappo/table/dataset.hpp
    include/quappo/table/table.hpp
    include/quappo/table/sample.hpp
    include/quappo/table/dataset_io.hpp
    include/quappo/table/dataset_manager.hpp

    include/quappo/gui/gui.hpp
    include/quappo/gui/gui_main.hpp
    include/quappo/gui/gui_mask.hpp
    include/quappo/gui/gui_tracker.hpp
    include/quappo/gui/zoom_label.hpp
    include/quappo/gui/editable_header.hpp
    include/quappo/gui/splash_screen.hpp
    include/quappo/gui/clickable_slider.hpp
    include/quappo/gui/video_label.hpp
    include/quappo/gui/current_frame_delegate.hpp

    include/quappo/tracker/tracker.hpp
    include/quappo/tracker/tracker_config.hpp
    include/quappo/tracker/tracker_worker.hpp
    include/quappo/tracker/simple_tracker.hpp
    include/quappo/tracker/base_tracker.hpp
)
set(PROJECT_UI
    ui/gui_main.ui
    ui/gui_mask.ui
    ui/gui_tracker.ui
)


qt_add_resources(quappo_resources
    resources/resources.qrc
)

add_executable(quappo 
    ${PROJECT_SOURCES}
    ${PROJECT_HEADER}
    ${PROJECT_UI}
    ${quappo_resources}
)

# Falls du Qt-Widgets verwendest:
set_target_properties(quappo PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)


target_include_directories(quappo PRIVATE
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)


target_link_libraries(quappo PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Multimedia
    Qt6::MultimediaWidgets
    Qt6::Svg
    ${OpenCV_LIBS}
    QRangeSlider
)


# MSVC: benötigte Laufzeit-DLLs von importierten Targets kopieren.
# Das erfasst u.a. DLLs, die CMake über die Targets kennt.

if(WIN32 AND CMAKE_VERSION VERSION_GREATER_EQUAL 3.21)
    add_custom_command(TARGET quappo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            $<TARGET_RUNTIME_DLLS:quappo>
            "$<TARGET_FILE_DIR:quappo>"
        COMMAND_EXPAND_LISTS
        VERBATIM
    )
    add_custom_command(TARGET quappo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:quappo>/imageformats"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${QUAPPO_QT_BIN}/../share/qt6/plugins/imageformats/qsvg.dll"
            "$<TARGET_FILE_DIR:quappo>/imageformats/qsvg.dll"
        VERBATIM
    )

    target_sources(quappo PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/icon.rc"
    )

    set_target_properties(quappo PROPERTIES
        WIN32_EXECUTABLE FALSE
    )
endif()



# ==========================================
# QUAPPO - WINDOWS RELEASE DEPLOYMENT
# ==========================================

option(QUAPPO_DEPLOY
    "Deploy Quappo runtime dependencies"
    OFF
)

##########################################
### Adjust paths of your installations ###
##########################################
set(QUAPPO_MINGW_BIN    
    "C:/msys64/ucrt64/bin"
    CACHE PATH "MinGW binary directory"
)

set(QUAPPO_OPENCV_DLL_DIR
    "C:/msys64/ucrt64/bin"
    CACHE PATH "OpenCV DLL directory"
)

set(QUAPPO_QT_BIN
    "C:/msys64/ucrt64/bin"
    CACHE PATH "Qt binary directory"
)
##########################################
##########################################
##########################################

if(WIN32 AND QUAPPO_DEPLOY AND TARGET quappo)

    set(DEPLOY_DIR "$<TARGET_FILE_DIR:quappo>")

    # Qt deployment tool
    find_program(WINDEPLOYQT_EXECUTABLE
        windeployqt.exe
        PATHS "${QUAPPO_QT_BIN}"
        NO_DEFAULT_PATH
        REQUIRED
    )

    add_custom_command(TARGET quappo POST_BUILD
        COMMAND "${WINDEPLOYQT_EXECUTABLE}"
            --release
            --compiler-runtime
            "$<TARGET_FILE:quappo>"
        COMMENT "Deploying Qt dependencies..."
        VERBATIM
    )

    # OpenCV DLLs
    file(GLOB OPENCV_DLLS
        "${QUAPPO_OPENCV_DLL_DIR}/libopencv*.dll"
        "${QUAPPO_OPENCV_DLL_DIR}/opencv*.dll"
    )

    if(NOT OPENCV_DLLS)
        message(WARNING "No OpenCV DLLs found in ${QUAPPO_OPENCV_DLL_DIR}")
    endif()

    foreach(DLL IN LISTS OPENCV_DLLS)
        add_custom_command(TARGET quappo POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DLL}" "${DEPLOY_DIR}"
            VERBATIM
        )
    endforeach()

    # MinGW runtime DLLs
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")

        set(MINGW_RUNTIME_DLLS
            libgcc_s_seh-1.dll
            libstdc++-6.dll
            libwinpthread-1.dll
        )

        foreach(DLL IN LISTS MINGW_RUNTIME_DLLS)
            if(EXISTS "${QUAPPO_MINGW_BIN}/${DLL}")
                add_custom_command(TARGET quappo POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${QUAPPO_MINGW_BIN}/${DLL}"
                        "${DEPLOY_DIR}/${DLL}"
                    COMMENT "Deploying ${DLL}"
                    VERBATIM
                )
            else()
                message(WARNING "Runtime DLL not found: ${QUAPPO_MINGW_BIN}/${DLL}")
            endif()
        endforeach()

    endif()

    message(STATUS "Quappo deployment enabled")

endif()


if(BUILD_TESTING)
    add_subdirectory(tests)
endif()