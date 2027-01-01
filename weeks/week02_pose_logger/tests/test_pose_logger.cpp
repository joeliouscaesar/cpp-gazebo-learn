#include "logger/pose_logger.hpp"
#include "logger/simulator.hpp"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

// Release-safe check macro (unlike assert(), this is NOT stripped out when NDEBUG is defined).
#define CHECK(cond)                                                                      \
    do {                                                                                 \
        if (!(cond)) {                                                                   \
            std::cerr << "CHECK failed at " << __FILE__ << ":" << __LINE__ << " -> "     \
                      << #cond << "\n";                                                  \
            return 1;                                                                    \
        }                                                                                \
    } while (false)

int main() {
    // Starter smoke test so `ctest` passes out of the box before you begin implementing.
    logger::Pose2D origin{};
    CHECK(std::abs(origin.x) < 1e-12);
    CHECK(std::abs(origin.y) < 1e-12);
    CHECK(std::abs(origin.theta) < 1e-12);

    // TODO(Week 2): Add tests as you implement PoseLogger and RobotSimulator:
    //
    // 1. RAII file creation & automatic close on scope exit:
    //    - Create a PoseLogger inside an inner `{ ... }` block pointing to `"test_raii.csv"`.
    //    - Check `is_open() == true`, log 2 poses, check `entry_count() == 2`.
    //    - After the block exits, open `"test_raii.csv"` with `std::ifstream` and verify
    //      it has 3 lines (1 header + 2 pose rows). Clean up with `std::remove("test_raii.csv")`.
    //
    // 2. Move constructor & move assignment:
    //    - Move-construct `PoseLogger moved(std::move(original))` and verify
    //      `!original.is_open()` and `moved.is_open()`.
    //    - Verify calling `original.log(...)` after move throws `std::runtime_error`.
    //
    // 3. Invalid path throws:
    //    - Verify `PoseLogger("/nonexistent_dir_week02/out.csv")` throws `std::runtime_error`.
    //
    // 4. RobotSimulator with unique_ptr + shared_ptr:
    //    - Create `shared_ptr<PoseLogger>` + `unique_ptr<CircularMotionModel>`, run 10 steps,
    //      and verify `entry_count() == 11` (initial pose + 10 steps) and expected final pose.

    std::cout << "All Week 2 checks passed!\n";
    return 0;
}
