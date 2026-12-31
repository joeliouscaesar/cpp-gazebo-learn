# parse double test 
add_executable(test_parse_double test_parse_double.cpp)
target_link_libraries(test_parse_double PRIVATE kinematics_lib)
add_test(NAME ParseDoubleTest COMMAND test_parse_double)

# compute body twist test
add_executable(test_compute_body_twist test_compute_body_twist.cpp)
target_link_libraries(test_compute_body_twist PRIVATE kinematics_lib)
add_test(NAME ComputeBodyTwist COMMAND test_compute_body_twist)

# normalize angle 
add_executable(test_normalize_angle test_normalize_angle.cpp)
target_link_libraries(test_normalize_angle kinematics_lib)
add_test(NAME NormalizeAngle COMMAND test_normalize_angle)

# euler step
add_executable(test_step_euler test_step_euler.cpp)
target_link_libraries(test_step_euler kinematics_lib)
add_test(NAME StepEuler COMMAND test_step_euler)