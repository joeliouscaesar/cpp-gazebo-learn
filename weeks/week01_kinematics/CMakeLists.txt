cmake_minimum_required(VERSION 3.16)
project(week01_kinematics VERSION 0.1.0 LANGUAGES CXX)

# Use standard C++17 (Gazebo Harmonic baseline; C++20 also works great for Jetty)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json in build/ for IDE / clangd tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Separate reusable kinematics library from the CLI executable
add_library(kinematics_lib
    src/diff_drive.cpp
)

target_include_directories(kinematics_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Executable target linking against our library
add_executable(kinematics_cli
    src/main.cpp
)

target_link_libraries(kinematics_cli
    PRIVATE
        kinematics_lib
)

# Enable strict compiler warnings to catch bugs early
if(MSVC)
    target_compile_options(kinematics_lib PRIVATE /W4)
    target_compile_options(kinematics_cli PRIVATE /W4)
else()
    target_compile_options(kinematics_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(kinematics_cli PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Tests
include(CTest)
if (BUILD_TESTING) 
    add_subdirectory(tests)
endif()


