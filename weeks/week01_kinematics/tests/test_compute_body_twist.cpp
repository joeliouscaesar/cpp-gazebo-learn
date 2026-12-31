#include <iostream>
#include "kinematics/diff_drive.hpp"
#include <cassert>

int main() {
    // testing compute_body_twist

    kinematics::RobotParams rp {0.5, 1.0};
    kinematics::WheelVelocities wv {3.0, 1.0};

    kinematics::Twist2D twister = kinematics::compute_body_twist(rp,wv);

    assert(twister.linear == 1.0);
    assert(twister.angular == -1.0);

    std::cout << "passed compute body twist tests" << std::endl;

}