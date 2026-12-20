
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(quappo_tests
    test_main.cpp
    sample_tests.cpp
    dataset_tests.cpp

    ${PROJECT_SOURCE_DIR}/src/table/sample.cpp
    ${PROJECT_SOURCE_DIR}/src/table/dataset.cpp
)

target_include_directories(quappo_tests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(quappo_tests PRIVATE
    GTest::gtest
    Qt6::Widgets
    ${OpenCV_LIBS}
)

include(GoogleTest)

gtest_discover_tests(quappo_tests)
