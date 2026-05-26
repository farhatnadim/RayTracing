cmake_minimum_required(VERSION 3.10)

project(RayTracingInOneWeekend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(inOneWeekend
    src/main.cc
    src/vec3.h
    src/color.h
    src/ray.h
)
