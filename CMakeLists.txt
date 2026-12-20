cmake_minimum_required(VERSION 3.20)

project(RaylibGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib CONFIG REQUIRED)

add_executable(RaylibGame main.cpp)

target_link_libraries(RaylibGame PRIVATE raylib)