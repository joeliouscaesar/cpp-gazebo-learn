#include <iostream>
#include <cassert>
#include "kinematics/diff_drive.hpp"

int main() {
    
    double kPi = 3.14159265358979323846;

    // at origin, facing down negative x axis
    kinematics::Pose2D before {0.0, 0.0, kPi};
    kinematics::Twist2D t2d {1.0, 0.0};
    double dt = 0.1;

    kinematics::Pose2D after = kinematics::step_euler(before, t2d, dt);

    assert(after.theta == kPi);
    assert(std::abs(after.y -  0.0) < 1e-6);
    assert(std::abs(after.x + 0.1) < 1e-6);

    std::cout << "passed euler step tests" << std::endl;

}
