cmake_minimum_required(VERSION 3.16)
project(week02_pose_logger VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json in build/ for IDE / clangd tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Reusable logger & simulator library
add_library(pose_logger_lib
    src/pose_logger.cpp
    src/simulator.cpp
)

target_include_directories(pose_logger_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# CLI executable
add_executable(pose_logger_cli
    src/main.cpp
)

target_link_libraries(pose_logger_cli
    PRIVATE
        pose_logger_lib
)

# Strict compiler warnings
if(MSVC)
    target_compile_options(pose_logger_lib PRIVATE /W4)
    target_compile_options(pose_logger_cli PRIVATE /W4)
else()
    target_compile_options(pose_logger_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(pose_logger_cli PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Unit tests via CTest (`ctest --test-dir build --output-on-failure`)
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
