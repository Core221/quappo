
add_executable(quappo_tests
    test_example.cpp
)

target_link_libraries(quappo_tests
    PRIVATE
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(quappo_tests)
