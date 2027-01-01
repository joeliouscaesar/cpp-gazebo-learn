#include "logger/simulator.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace logger {

CircularMotionModel::CircularMotionModel(double linear_vel, double angular_vel)
    : linear_vel_(linear_vel), angular_vel_(angular_vel) {}

Pose2D CircularMotionModel::step(const Pose2D& current, double dt) const {
    // TODO(Week 2): Advance `current` forward by `dt` using `linear_vel_` and `angular_vel_`.
    // You can use Euler integration (or exact ICC arc integration from Week 1!).
    (void)dt;
    return current;
}

RobotSimulator::RobotSimulator(std::unique_ptr<MotionModel> model,
                               std::shared_ptr<PoseLogger> logger,
                               Pose2D initial_pose)
    : model_(std::move(model)),
      logger_(std::move(logger)),
      pose_(initial_pose) {
    // TODO(Week 2): Validate that `model_` and `logger_` are non-null, throwing
    // `std::invalid_argument` if either is nullptr.
}

void RobotSimulator::run(double dt, int steps) {
    // TODO(Week 2):
    // 1. Log the initial pose at t = 0.0: `logger_->log(0.0, pose_);`
    // 2. For `step = 1..steps`:
    //      - Update `pose_ = model_->step(pose_, dt);`
    //      - Log `(static_cast<double>(step) * dt, pose_)`
    (void)dt;
    (void)steps;
}

const Pose2D& RobotSimulator::current_pose() const {
    return pose_;
}

}  // namespace logger
