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
    src/camera.h
    src/settings.h
    src/image.h
)

# ---- Unit tests (doctest, vendored in tests/doctest.h) ----
option(BUILD_TESTS "Build the unit tests" ON)

if(BUILD_TESTS)
    enable_testing()

    add_executable(unit_tests
        tests/doctest_main.cpp
        tests/test_vec3.cpp
        tests/test_ray.cpp
        tests/test_camera.cpp
        tests/test_color.cpp
        tests/test_settings.cpp
        tests/test_ray_color.cpp
        tests/test_image.cpp
    )
    target_include_directories(unit_tests PRIVATE src tests)

    add_test(NAME unit_tests COMMAND unit_tests)
endif()
