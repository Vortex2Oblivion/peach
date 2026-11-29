cmake_minimum_required(VERSION 4.1)
project(peach_test VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 20)

add_executable(${PROJECT_NAME} Main.cpp
        MyScene.cpp
        MyScene.hpp)

add_subdirectory(../ peach)
target_link_libraries(${PROJECT_NAME} peach)