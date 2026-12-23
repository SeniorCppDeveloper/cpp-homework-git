cmake_minimum_required(VERSION 3.16)
project(cpp_homework_git LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_subdirectory(geometry_lab)
add_subdirectory(hospital-lab)
add_subdirectory(hw-alg)
add_subdirectory(static-inline-hw)
add_subdirectory(templates-hw2)
add_subdirectory(templates-hw3)
add_subdirectory(testing-hw)
add_subdirectory(union-hw)
