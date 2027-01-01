add_executable(test_pose_logger test_pose_logger.cpp)
target_link_libraries(test_pose_logger PRIVATE pose_logger_lib)

if(MSVC)
    target_compile_options(test_pose_logger PRIVATE /W4)
else()
    target_compile_options(test_pose_logger PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME PoseLoggerTests COMMAND test_pose_logger)
