#pragma once

#include "logger/pose_logger.hpp"

#include <memory>

namespace logger {

/// Abstract interface for a 2D robot motion model.
/// Owned via `std::unique_ptr<MotionModel>` to practice polymorphism without raw `new`/`delete`.
class MotionModel {
public:
    // Always give polymorphic base classes a virtual destructor!
    virtual ~MotionModel() = default;

    /// Advance `current` pose forward by `dt` seconds and return the next pose.
    virtual Pose2D step(const Pose2D& current, double dt) const = 0;
};

/// Simple constant-velocity circular/straight motion model (linear v, angular omega).
class CircularMotionModel final : public MotionModel {
public:
    CircularMotionModel(double linear_vel, double angular_vel);

    Pose2D step(const Pose2D& current, double dt) const override;

private:
    double linear_vel_;
    double angular_vel_;
};

/// Runs a simulated robot trajectory and writes poses to a shared `PoseLogger`.
///
/// Notice the Rule of Zero here: because `model_` (`unique_ptr`) and `logger_` (`shared_ptr`)
/// manage their own lifetimes via RAII, `RobotSimulator` needs no custom destructor!
class RobotSimulator {
public:
    /// Takes exclusive ownership of `model` and shared ownership of `logger`.
    /// Throws `std::invalid_argument` if either pointer is null.
    RobotSimulator(std::unique_ptr<MotionModel> model,
                   std::shared_ptr<PoseLogger> logger,
                   Pose2D initial_pose = {});

    /// Log the initial pose at t = 0, then step and log `steps` iterations of duration `dt`.
    void run(double dt, int steps);

    /// Read-only access to the robot's current pose.
    const Pose2D& current_pose() const;

private:
    std::unique_ptr<MotionModel> model_;
    std::shared_ptr<PoseLogger> logger_;
    Pose2D pose_;
};

}  // namespace logger
