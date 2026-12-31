#include <iostream>
#include <cassert>
#include "kinematics/diff_drive.hpp"

int main() {
    double kPi = 3.14159265358979323846;

    double ang0 {1.0};
    kinematics::normalize_angle(ang0);
    assert(ang0 == 1.0);

    double ang1 {kPi * 3 / 2};
    kinematics::normalize_angle(ang1);
    assert(std::abs(ang1 - (-kPi / 2)) < 1e-6);

    double ang2 {-kPi * 5 / 2};
    kinematics::normalize_angle(ang2);
    assert(std::abs(ang2 - (-kPi/2)) < 1e-6);

    std::cout << "passed normalize angles tests" << std::endl;
}