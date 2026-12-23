cmake_minimum_required(VERSION 3.16)
project(testing_hw CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()

add_executable(testing_hw test.cpp functions.cpp)
target_include_directories(testing_hw PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(GTest_FOUND)
    target_link_libraries(testing_hw PRIVATE GTest::gtest GTest::gtest_main)
else()
    target_link_libraries(testing_hw PRIVATE gtest gtest_main)
endif()

add_test(NAME testing_hw COMMAND testing_hw)
