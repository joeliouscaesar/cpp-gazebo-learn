#include "kinematics/diff_drive.hpp"

#include <iomanip>
#include <iostream>

namespace {

void print_usage(const char* program_name) {
    std::cerr << "Usage:\n"
              << "  " << program_name
              << " <omega_left> <omega_right> <dt> <steps> <use_icc> [wheel_radius] [wheel_base]\n\n"
              << "Example:\n"
              << "  " << program_name << " 10.0 10.0 0.1 10 1\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    // Starter smoke check: runs with no arguments so you can verify your build right away.
    // TODO(Week 1): Once parse_double() is implemented, require at least 5 arguments
    // (program name + omega_left, omega_right, dt, steps) and parse optional wheel_radius & wheel_base.
    if (argc != 6 && argc != 8) {
        print_usage(argv[0]);
        return 1;
        // return (argc == 1) ? 0 : 1;
    }

    kinematics::RobotParams params{};
    kinematics::WheelVelocities wheels{};
    double dt = 0.0;
    double steps_raw = 0.0;

    // TODO(Week 1): Use kinematics::parse_double() to parse argv[1..4] (and argv[5..6] if argc == 7).
    // Validate that dt > 0, steps >= 0 (and is an integer), wheel_radius > 0, and wheel_base > 0.
    // If any argument fails validation, print an error + print_usage(argv[0]) and return 1.
    bool ok = kinematics::parse_double(argv[1], &wheels.left) &&
              kinematics::parse_double(argv[2], &wheels.right) &&
              kinematics::parse_double(argv[3], &dt) &&
              kinematics::parse_double(argv[4], &steps_raw);
    
    int use_icc = std::stoi(argv[5]);
    
    if (ok && argc == 8) {
        ok = kinematics::parse_double(argv[6], &params.wheel_radius) &&
             kinematics::parse_double(argv[7], &params.wheel_base);
    }

    if (!ok || dt <= 0.0 || steps_raw < 0.0 || params.wheel_radius <= 0.0 || params.wheel_base <= 0.0) {
        std::cerr << "Error: invalid numeric arguments.\n\n";
        print_usage(argv[0]);
        return 1;
    }

    const int steps = static_cast<int>(steps_raw);
    kinematics::Pose2D pose{};


    if (use_icc) {
        std::cout << "using icc" << std::endl;
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "step\tt (s)\tx (m)\ty (m)\ttheta (rad)\n";
        std::cout << "0\t0.0000\t" << pose.x << "\t" << pose.y << "\t" << pose.theta << "\n";

        // Simulation loop: steps the robot pose forward using your step_euler() implementation.
        // TODO(Week 1): Tighten validation above so non-integer step counts (e.g. "3.5") are rejected,
        // and remove the temporary `argc == 1` starter bypass once you've implemented diff_drive.cpp.
        for (int step = 1; step <= steps; ++step) {
            pose = kinematics::step_icc(wheels, params, pose, dt);
            // pose = kinematics::step_euler(pose, twist, dt);
            const double t = static_cast<double>(step) * dt;
            std::cout << step << "\t" << t << "\t" << pose.x << "\t" << pose.y << "\t" << pose.theta << "\n";
        }

    }else {
        std::cout << "using euler step" << std::endl;
        const kinematics::Twist2D twist = kinematics::compute_body_twist(params, wheels);
        std::cout << std::fixed << std::setprecision(4);
        std::cout << "Body Twist -> v = " << twist.linear << " m/s, omega = " << twist.angular << " rad/s\n\n";
        std::cout << "step\tt (s)\tx (m)\ty (m)\ttheta (rad)\n";
        std::cout << "0\t0.0000\t" << pose.x << "\t" << pose.y << "\t" << pose.theta << "\n";

        // Simulation loop: steps the robot pose forward using your step_euler() implementation.
        // TODO(Week 1): Tighten validation above so non-integer step counts (e.g. "3.5") are rejected,
        // and remove the temporary `argc == 1` starter bypass once you've implemented diff_drive.cpp.
        for (int step = 1; step <= steps; ++step) {
            pose = kinematics::step_euler(pose, twist, dt);
            const double t = static_cast<double>(step) * dt;
            std::cout << step << "\t" << t << "\t" << pose.x << "\t" << pose.y << "\t" << pose.theta << "\n";
        }
    }

    return 0;
}
