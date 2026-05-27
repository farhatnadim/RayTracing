cmake_minimum_required(VERSION 3.14)

project(visual_validation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Help find_package locate Homebrew-installed glfw3 and glm on macOS.
if(APPLE)
    list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew" "/usr/local")
endif()

find_package(glfw3 3.3 REQUIRED)
find_package(glm REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(visualize src/main.cpp)
target_link_libraries(visualize PRIVATE glfw glm::glm OpenGL::GL)

if(APPLE)
    # macOS still ships OpenGL but marks it deprecated. Silence those warnings.
    target_compile_definitions(visualize PRIVATE GL_SILENCE_DEPRECATION)
    target_link_libraries(visualize PRIVATE "-framework Cocoa" "-framework IOKit")
endif()
