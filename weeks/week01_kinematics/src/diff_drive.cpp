#include "kinematics/diff_drive.hpp"

#include <cmath>
#include <cstdlib>

namespace kinematics {

namespace {
constexpr double kPi = 3.14159265358979323846;
}  // namespace

Twist2D compute_body_twist(const RobotParams& params, const WheelVelocities& wheels) {
    // Compute left/right wheel linear speeds (v_L, v_R) using params.wheel_radius,
    // then return Twist2D{linear, angular} using params.wheel_base.
    // Guard against params.wheel_base <= 0.0 if appropriate.
    double v_L = params.wheel_radius * wheels.left;
    double v_R = params.wheel_radius * wheels.right;
    double linear = (v_L + v_R) / 2.0;
    double angular = (v_R - v_L) / params.wheel_base;
    return Twist2D{linear, angular};
}

void normalize_angle(double& angle) {
    // TODO(Week 1): Wrap `angle` in-place so that it lies in (-kPi, kPi].
    // Hint: a simple while-loop adding/subtracting 2 * kPi (or std::fmod) works well.

    while (angle > kPi) {
        angle -= 2*kPi;
    }

    while (angle <= -kPi) {
        angle += 2*kPi;
    }

    return;
}

Pose2D step_euler(const Pose2D& current, const Twist2D& twist, double dt) {
    // TODO(Week 1): Compute the next Pose2D from `current`, `twist`, and `dt`:
    //   x_next     = current.x + twist.linear * std::cos(current.theta) * dt
    //   y_next     = current.y + twist.linear * std::sin(current.theta) * dt
    //   theta_next = current.theta + twist.angular * dt   (then call normalize_angle)
    double x_next = current.x + twist.linear * std::cos(current.theta) * dt;
    double y_next = current.y + twist.linear * std::sin(current.theta) * dt;
    double theta_next = current.theta + twist.angular * dt;
    kinematics::normalize_angle(theta_next);

    return Pose2D{x_next, y_next, theta_next};
}

bool parse_double(const char* text, double* out_value) {
    // 1. Return false if `text == nullptr`, `out_value == nullptr`, or `text[0] == '\0'`.
    if (text == nullptr || out_value == nullptr) {
        return false;
    }
    else if (text[0] == '\0') {
        return false;
    }
    // 2. Use std::strtod(text, &end_ptr) to parse the string.
    char* end_ptr {nullptr};
    double parsed = std::strtod(text, &end_ptr);
    
    // 3. Reject partial parses (check `end_ptr == text` or `*end_ptr != '\0'`) and non-finite values.
    if (end_ptr == text || *end_ptr != '\0') {
        return false;
    }
    if (std::isinf(parsed)) {
        return false;
    }

    // 4. Write the parsed value to `*out_value` and return true.
    *out_value = parsed;
    return true;
}

Pose2D step_icc(const WheelVelocities& wheel_velocities, const RobotParams& params, const Pose2D& pose, double dt){
    // calculates the icc location given the wheel velocities
    double v_L = params.wheel_radius*wheel_velocities.left;
    double v_R = params.wheel_radius*wheel_velocities.right;
    if (wheel_velocities.left == wheel_velocities.right) {
        // in this case we just go straight
        return Pose2D {
            pose.x + std::cos(pose.theta) * v_L, 
            pose.y + std::sin(pose.theta) * v_L,
            pose.theta
        };
    }
    // icc on straight line between left/right wheels, where center is 0
    // (i.e. left wheel at -L/2, right wheel at L/2)
    double icc_rel = params.wheel_base/2.0*(v_L + v_R) / (v_L - v_R);
    double x_icc = pose.x + icc_rel * std::sin(pose.theta);
    double y_icc = pose.y - icc_rel * std::cos(pose.theta);

    // calculate the rotational velocity relative to icc
    double omega = 0.0;
    if (icc_rel < 0.0) {
        // in this case icc is left of right wheel
        omega = wheel_velocities.right / (params.wheel_base / 2.0 - icc_rel);
    } else {
        // in this case icc_rel is 0.0 or positive, so we can use the left wheel
        // note sign flip, if icc_rel is right of left wheel, positive linear vel is 
        // negative rotation
        omega = wheel_velocities.left / (-params.wheel_base / 2.0 - icc_rel);
    }
    // calculate new theta
    double new_theta = pose.theta + dt * omega;
    normalize_angle(new_theta);
    // calculate new x/y based on 
    double new_x = x_icc + (-1.0) * icc_rel * std::sin(new_theta);
    double new_y = y_icc + icc_rel * std::cos(new_theta); 

    return Pose2D {new_x, new_y, new_theta};
}



}  // namespace kinematics
