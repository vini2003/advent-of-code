cmake_minimum_required(VERSION 4.4)
project(2026)

set(CMAKE_CXX_STANDARD 23)

add_executable(2026
        1/main.cpp)

configure_file(1/input input COPYONLY)