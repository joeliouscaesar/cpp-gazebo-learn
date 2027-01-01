#include "logger/pose_logger.hpp"
#include "logger/simulator.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace {

/// Demonstrates passing a `const PoseLogger&` — only `const` member functions can be called here.
void print_logger_summary(const logger::PoseLogger& log) {
    std::cout << "Log file:    " << log.file_path() << "\n"
              << "Open?        " << (log.is_open() ? "yes" : "no") << "\n"
              << "Entries:     " << log.entry_count() << "\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        const std::string output_path = (argc >= 2) ? argv[1] : "trajectory.csv";
        const double dt = (argc >= 3) ? std::stod(argv[2]) : 0.1;
        const int steps = (argc >= 4) ? std::stoi(argv[3]) : 50;

        // Shared ownership: main() and RobotSimulator both hold a shared_ptr to the same logger.
        auto pose_logger = std::make_shared<logger::PoseLogger>(output_path);
        std::cout << "Logger created (use_count = " << pose_logger.use_count() << ")\n";

        {
            // Exclusive ownership: MotionModel is created with std::make_unique (no raw `new`!)
            // and moved into RobotSimulator.
            auto model = std::make_unique<logger::CircularMotionModel>(0.5, 0.25);
            logger::RobotSimulator sim(std::move(model), pose_logger);

            std::cout << "Inside simulator scope (logger use_count = "
                      << pose_logger.use_count() << ")\n";

            sim.run(dt, steps);

            const logger::Pose2D& final_pose = sim.current_pose();
            std::cout << "Final pose -> x=" << final_pose.x
                      << ", y=" << final_pose.y
                      << ", theta=" << final_pose.theta << "\n";
        }
        // `sim` and its `std::unique_ptr<MotionModel>` have now been destroyed automatically.
        std::cout << "After simulator scope (logger use_count = "
                  << pose_logger.use_count() << ")\n\n";

        print_logger_summary(*pose_logger);
        // When `main()` returns, the last `shared_ptr` releases `PoseLogger`, invoking `~PoseLogger()`
        // to flush and close the file automatically via RAII.
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
