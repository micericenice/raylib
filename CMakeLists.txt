cmake_minimum_required(VERSION 3.20)

project(RaylibGame LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(raylib CONFIG REQUIRED)

add_executable(RaylibGame main.cpp physac_impl.c)

target_link_libraries(RaylibGame PRIVATE raylib)

find_path(PHYSAC_INCLUDE_DIRS "physac.h")
target_include_directories(RaylibGame PRIVATE ${PHYSAC_INCLUDE_DIRS})