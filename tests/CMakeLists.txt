
add_executable(quappo_tests
    test_example.cpp
    test_sample.cpp
    test_dataset.cpp
    test_dataset_io.cpp
)

set_target_properties(quappo_tests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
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
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/table/sample.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/table/dataset.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/../src/table/dataset_io.cpp
)

include(GoogleTest)

gtest_discover_tests(quappo_tests)
