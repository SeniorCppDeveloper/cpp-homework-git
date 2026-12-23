cmake_minimum_required(VERSION 3.16)
project(geometry_lab CXX)

set(CMAKE_CXX_STANDARD 17)

add_library(geometry src/geometry.cpp)
target_include_directories(geometry PUBLIC include)

add_executable(geometry_app app/main.cpp)
target_link_libraries(geometry_app PRIVATE geometry)
