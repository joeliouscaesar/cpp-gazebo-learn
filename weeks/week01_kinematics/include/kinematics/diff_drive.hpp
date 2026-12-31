#pragma once

namespace kinematics {

/// 2D robot pose in the world frame (meters, meters, radians).
struct Pose2D {
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;
};

/// Physical geometry of a differential-drive robot (meters).
struct RobotParams {
    double wheel_radius = 0.05;  // r: radius of each drive wheel (m)
    double wheel_base = 0.30;    // L: distance between left and right wheel centers (m)
};

/// Commanded wheel angular velocities (rad/s).
struct WheelVelocities {
    double left = 0.0;
    double right = 0.0;
};

/// Resulting robot body velocity in the robot frame.
struct Twist2D {
    double linear = 0.0;   // v: forward velocity (m/s)
    double angular = 0.0;  // omega: yaw rate (rad/s)
};

/// Convert wheel angular velocities (rad/s) into robot body twist (m/s, rad/s).
/// Notice: structs are passed by const-reference (`const T&`) to avoid unnecessary copies
/// while guaranteeing this function cannot mutate the caller's data.
Twist2D compute_body_twist(const RobotParams& params, const WheelVelocities& wheels);

/// Wrap an angle (in radians) in-place into the range (-pi, pi].
/// Notice: passed by non-const reference (`double&`) because mutation is the goal.
void normalize_angle(double& angle);

/// Advance a 2D pose forward by `dt` seconds using Euler integration.
Pose2D step_euler(const Pose2D& current, const Twist2D& twist, double dt);

/// Safely parse a C-string into a double.
/// Notice: uses pointers (`const char*`, `double*`) to practice nullptr checks and C-API boundaries.
/// Returns true and writes to `*out_value` on success; returns false on null/invalid input.
bool parse_double(const char* text, double* out_value);

Pose2D step_icc(const WheelVelocities& wheel_velocities, const RobotParams& params, const Pose2D& pose, double dt);

}  // namespace kinematics
