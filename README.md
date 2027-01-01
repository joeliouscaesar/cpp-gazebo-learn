# 10-Week Course: Modern C++ & Gazebo

A self-directed, hands-on curriculum going from Modern C++ & CMake fundamentals to custom Gazebo simulation plugins.

- **Interactive Syllabus:** Open [docs/10_week_modern_c_gazebo_course.html](docs/10_week_modern_c_gazebo_course.html) in a browser for the interactive progress checklist and print/PDF view.

## Repository Structure

This repo uses a **week-first** layout with **standalone CMake projects** and **per-week SDF snapshots**:

- `docs/` — Course syllabus and cross-cutting reference notes.
- `weeks/weekXX_<topic>/` — Everything for that week in one place:
  - `README.md` — Reading links, study notes, experiments, and assignment specification.
  - `CMakeLists.txt` — Independent build configuration for that week's project.
  - `include/`, `src/` — C++ headers and implementation files.
  - `models/`, `worlds/` — (Weeks 4+) Snapshot of the robot and world SDF files used that week so earlier weeks stay runnable as-is.

## Target Environment (Linux)

- **Compiler & Build:** `g++` (or `clang++`), `cmake`, and `ninja` or `make` (plus `gdb` for debugging).
- **Gazebo (Weeks 4–10):** Install **Gazebo Jetty** ([Ubuntu install guide](https://gazebosim.org/docs/jetty/install_ubuntu/) — current standalone LTS, supported through May 2031) or **Gazebo Harmonic** ([Ubuntu install guide](https://gazebosim.org/docs/harmonic/install_ubuntu/)) if you plan to bridge into ROS 2 Jazzy.
  - *Avoid* tutorials using `gazebo` or `gazebo11` (Gazebo Classic, EOL Jan 2025) — modern Gazebo uses `gz sim` and a different C++ plugin API.

## Core Course Resources

- **Modern C++:** [LearnCpp.com](https://www.learncpp.com/) (primary free reference) · [cppreference.com](https://en.cppreference.com/w/) (standard library lookup) · [*A Tour of C++* (3rd Ed.)](https://www.stroustrup.com/tour3.html)
- **CMake:** [Official CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html)
- **Gazebo Sim:** [Gazebo Jetty Tutorials](https://gazebosim.org/docs/jetty/tutorials/) · [Gazebo Harmonic Tutorials](https://gazebosim.org/docs/harmonic/tutorials/) · [`gz-sim` on GitHub](https://github.com/gazebosim/gz-sim) ([`examples/plugin`](https://github.com/gazebosim/gz-sim/tree/main/examples/plugin), [`src/systems`](https://github.com/gazebosim/gz-sim/tree/main/src/systems))

## Course Schedule

| Week | Focus & Core Concepts | Hands-On Project | Folder |
| :--- | :--- | :--- | :--- |
| **Week 1** | C++ Toolchain & Memory Basics | CLI Kinematics Calculator | [weeks/week01_kinematics](weeks/week01_kinematics/) |
| **Week 2** | Classes, RAII & Smart Pointers | Pose & Trajectory Logger | [weeks/week02_pose_logger](weeks/week02_pose_logger/) |
| **Week 3** | STL, Lambdas & Concurrency | In-Memory Pub/Sub Bus | *(upcoming)* |
| **Week 4** | SDFormat (SDF) & World Building | Custom Mobile Robot | *(upcoming)* |
| **Week 5** | `gz-transport` & Protobuf in C++ | C++ Teleop Node | *(upcoming)* |
| **Week 6** | Sensors & Closed-Loop Control | Autonomous Obstacle Avoider | *(upcoming)* |
| **Week 7** | Gazebo's ECS Architecture | "Hello World" System Plugin | *(upcoming)* |
| **Week 8** | Actuation & Custom Physics Plugins | Custom PID Controller Plugin | *(upcoming)* |
| **Weeks 9–10** | Capstone Integration | Autonomous Mission | *(upcoming)* |

## Building a Week's Project

Each week builds independently out-of-source:

```bash
cd weeks/week01_kinematics
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```
