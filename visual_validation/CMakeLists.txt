cmake_minimum_required(VERSION 3.14)

project(visual_validation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Help find_package locate Homebrew-installed glfw3 and glm on macOS.
# On Windows, point CMake at vcpkg via -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake
if(APPLE)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew" "/usr/local")
endif()

find_package(glfw3 3.3 REQUIRED)
find_package(glm REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(visualize src/main.cpp)
target_link_libraries(visualize PRIVATE glfw glm::glm OpenGL::GL)

# <cmath> only exposes M_PI when this is defined on MSVC; harmless elsewhere.
target_compile_definitions(visualize PRIVATE _USE_MATH_DEFINES)

if(APPLE)
    # macOS provides OpenGL 3.3 headers directly (<OpenGL/gl3.h>), no loader
    # needed, but the framework is marked deprecated — silence those warnings.
    target_compile_definitions(visualize PRIVATE GL_SILENCE_DEPRECATION)
    target_link_libraries(visualize PRIVATE "-framework Cocoa" "-framework IOKit")
elseif(WIN32)
    # Windows: need an extension loader for OpenGL 3.3 core. Expects GLEW
    # available via vcpkg (vcpkg install glew glfw3 glm).
    find_package(GLEW REQUIRED)
    target_link_libraries(visualize PRIVATE GLEW::GLEW)
    if(MSVC)
        target_compile_options(visualize PRIVATE /utf-8)
    endif()
else()
    # Linux / other Unix: same loader story as Windows.
    find_package(GLEW REQUIRED)
    target_link_libraries(visualize PRIVATE GLEW::GLEW)
endif()
