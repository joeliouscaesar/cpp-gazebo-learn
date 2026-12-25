# Week 1: C++ Toolchain & Memory Basics

**Core Concepts:** Compilers (`g++` / `clang++`), `CMakeLists.txt`, headers vs. source files, stack vs. heap, pointers, and references.  
**Hands-On Project:** CLI Kinematics Calculator — a multi-file CMake project that computes 2D forward kinematics for a differential-drive robot.

---

## 1. Curated Readings

Work through the core topics below before diving into the assignment (skim first, then reference back while coding):

- **[LearnCpp.com](https://www.learncpp.com/)** (primary free reference):
  - **Toolchain & Compilation:**
    - [Introduction to the Compiler, Linker, and Libraries](https://www.learncpp.com/cpp-tutorial/introduction-to-the-compiler-linker-and-libraries/)
  - **Multi-File Programs & Headers:**
    - [Programs with Multiple Code Files](https://www.learncpp.com/cpp-tutorial/programs-with-multiple-code-files/)
    - [Header Files](https://www.learncpp.com/cpp-tutorial/header-files/)
    - [Header Guards](https://www.learncpp.com/cpp-tutorial/header-guards/)
  - **References & Pointers:**
    - [Lvalue References](https://www.learncpp.com/cpp-tutorial/lvalue-references/)
    - [Pass by Lvalue Reference](https://www.learncpp.com/cpp-tutorial/pass-by-lvalue-reference/)
    - [Introduction to Pointers](https://www.learncpp.com/cpp-tutorial/introduction-to-pointers/)
    - [Null Pointers](https://www.learncpp.com/cpp-tutorial/null-pointers/)
    - [Pass by Address](https://www.learncpp.com/cpp-tutorial/pass-by-address/)
  - **Memory Model:**
    - [The Stack and the Heap](https://www.learncpp.com/cpp-tutorial/the-stack-and-the-heap/) *(you will replace raw `new`/`delete` with RAII and smart pointers in Week 2 — focus on where objects live and their lifetimes)*
- **[Official CMake Tutorial](https://cmake.org/cmake/help/latest/guide/tutorial/index.html):**
  - **Step 1: Getting Started with CMake** (`cmake_minimum_required`, `project`, `add_executable`, `add_library`, `target_include_directories`, `target_link_libraries`).
- **[*A Tour of C++* (3rd Ed., Bjarne Stroustrup)](https://www.stroustrup.com/tour3.html)** *(optional companion)*:
  - Chapter 1 (The Basics) & Chapter 2 (User-Defined Types — `struct`s).
- **Standard Library Lookup ([cppreference.com](https://en.cppreference.com/w/)):**
  - [`std::strtod`](https://en.cppreference.com/w/cpp/string/byte/strtof) & [`std::isfinite`](https://en.cppreference.com/w/cpp/numeric/math/isfinite) (handy for `parse_double`) · [`<cmath>`](https://en.cppreference.com/w/cpp/header/cmath) (`std::cos`, `std::sin`, `std::fmod`).

---

## 2. Quick Study Notes

### Compilation Pipeline & Multi-File Projects
Every `.cpp` file is compiled into a separate **translation unit** (`.o` object file), and then the **linker** stitches them together:

```text
.hpp + .cpp  --(preprocess)-->  expanded source  --(compile)-->  .o object file  --(link)-->  executable / library
```

- **Headers (`.hpp`)** hold *declarations*: `struct` definitions, function signatures, and inline/template code. Always protect them with `#pragma once` (or `#ifndef` include guards) so including a header twice doesn't cause redefinition errors.
- **Sources (`.cpp`)** hold *definitions*: the actual function bodies. Putting non-inline function definitions in a header and including it in two `.cpp` files triggers a **multiple definition** linker error.
- **Compiler error vs. Linker error:**
  - *Compiler error* (`error: 'foo' was not declared in this scope`): missing declaration or `#include`.
  - *Linker error* (`undefined reference to 'foo'`): declared in a header, but the `.cpp` defining it wasn't compiled or linked into the target.

### Stack vs. Heap
- **Stack:** Fast, automatic storage tied to lexical scope (`{ ... }`). Local variables like `Pose2D pose{};` live here and are destroyed automatically when the scope exits. Prefer stack allocation by default.
- **Heap (Free Store):** Dynamically allocated memory whose lifetime outlives a single scope. Manually managed via `new`/`delete` in older C++, and via containers (`std::vector`) or smart pointers (`std::unique_ptr`) in Modern C++ (covered in Week 2).

### References vs. Pointers
| Feature | Reference (`T&` / `const T&`) | Pointer (`T*` / `const T*`) |
| :--- | :--- | :--- |
| Can be null? | No (must bind to a valid object) | Yes (`nullptr`) — always check before dereferencing |
| Can be reseated? | No (alias for one object for life) | Yes (can point to different addresses) |
| Syntax | Looks like a normal variable (`x`) | Address-of (`&x`), dereference (`*p` / `p->field`) |
| Typical use | Function inputs (`const T&`), required out/in-out params (`T&`) | Optional parameters, C APIs (`argv`), low-level/nullable handles |

**Rule of thumb:** Pass small primitives (`int`, `double`) by value; pass structs/objects by `const T&` when reading; use `T&` when mutating a required argument; use `T*` only when "no object" (`nullptr`) is a meaningful state.

---

## 3. Weekly Study Loop

### Day 1–2: Read & Compile the Starter
1. Verify your Linux toolchain is installed:
   ```bash
   g++ --version
   cmake --version
   ```
2. Build and run the starter project out-of-source:
   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
   cmake --build build
   ./build/kinematics_cli
   ```
3. Inspect `CMakeLists.txt`, `include/kinematics/diff_drive.hpp`, `src/diff_drive.cpp`, and `src/main.cpp` to trace how `kinematics_lib` is compiled and linked into `kinematics_cli`.

### Day 3–4: Break & Modify Experiments
Try each of these intentionally (and revert afterward) so you recognize the error messages later:
1. **Trigger a linker error:** Comment out `src/diff_drive.cpp` in `CMakeLists.txt` (or comment out `target_link_libraries`) and rebuild. Read the exact `undefined reference` message.
2. **Trigger a header-guard error:** Remove `#pragma once` from `diff_drive.hpp`, include `diff_drive.hpp` twice in `main.cpp`, and rebuild.
3. **Inspect `const`-correctness:** Try modifying `current.x = 0.0;` inside `step_euler(...)` and read the compiler diagnostic.
4. **Compare raw `g++` vs. CMake:** Compile the project manually with one `g++` command (`g++ -std=c++17 -Wall -Wextra -Iinclude src/diff_drive.cpp src/main.cpp -o manual_cli`) and delete `manual_cli` afterward.

### Day 5–7: Build the Assignment
Complete all `// TODO` items in `src/diff_drive.cpp` and `src/main.cpp` to finish the CLI Kinematics Calculator below.

---

## 4. Assignment: CLI Differential-Drive Kinematics Calculator

### Problem Statement
Implement a command-line simulator that computes the 2D pose `(x, y, theta)` of a two-wheeled differential-drive robot given wheel parameters, left/right wheel angular velocities, time step `dt`, and number of steps `N`.

### Kinematics Model
Given:
- Wheel radius `r` (meters)
- Wheelbase / track width `L` (distance between left and right wheel centers, meters)
- Left and right wheel angular velocities `omega_L`, `omega_R` (rad/s)

1. **Wheel linear speeds (m/s):**
   ```text
   v_L = r * omega_L
   v_R = r * omega_R
   ```
2. **Robot body twist:**
   ```text
   v     = (v_R + v_L) / 2.0        // forward linear velocity (m/s)
   omega = (v_R - v_L) / L          // yaw angular velocity (rad/s)
   ```
3. **2D Euler pose integration over time step `dt` (seconds):**
   ```text
   x_next     = x + v * cos(theta) * dt
   y_next     = y + v * sin(theta) * dt
   theta_next = normalize_angle(theta + omega * dt)
   ```
4. **Angle normalization:** Wrap `theta` into `(-pi, pi]` so headings stay readable over long runs.

### Required Tasks
1. **`compute_body_twist` (`src/diff_drive.cpp`):** Convert wheel angular velocities (`rad/s`) and robot parameters into a `Twist2D`.
2. **`normalize_angle` (`src/diff_drive.cpp`):** Wrap an angle in-place via `double&` into `(-pi, pi]`.
3. **`step_euler` (`src/diff_drive.cpp`):** Compute and return the next `Pose2D` using Euler integration and `normalize_angle`.
4. **`parse_double` (`src/diff_drive.cpp`):** Safely parse a C-string (`const char*`) into a `double*` output pointer:
   - Return `false` if `text == nullptr`, `out_value == nullptr`, the string is empty, or trailing non-numeric characters exist.
   - Return `true` and write `*out_value` on success.
5. **CLI interface (`src/main.cpp`):**
   - Accept positional arguments:
     ```bash
     ./build/kinematics_cli <omega_left> <omega_right> <dt> <steps> [wheel_radius] [wheel_base]
     ```
   - Print a clear usage message and return a non-zero exit code on invalid arguments.
   - Simulate `steps` iterations starting from `(0, 0, 0)` and print a formatted table (`step, t, x, y, theta`).

### Verification Test Cases
Use default parameters `r = 0.05 m`, `L = 0.30 m`:

1. **Straight line:** `omega_L = 10`, `omega_R = 10`, `dt = 0.1`, `steps = 10`
   - `v = 0.5 m/s`, `omega = 0 rad/s`
   - After `1.0 s`: `x ≈ 0.500`, `y ≈ 0.000`, `theta ≈ 0.000`
2. **Spin in place (CCW):** `omega_L = -3`, `omega_R = 3`, `dt = 0.1`, `steps = 10`
   - `v = 0.0 m/s`, `omega = 1.0 rad/s`
   - After `1.0 s`: `x ≈ 0.000`, `y ≈ 0.000`, `theta ≈ 1.000`
3. **Curved arc:** `omega_L = 4`, `omega_R = 8`, `dt = 0.05`, `steps = 20`
   - `v = 0.3 m/s`, `omega ≈ 0.6667 rad/s`
   - Robot curves left (`x > 0`, `y > 0`, `theta ≈ 0.667 rad`).

### Stretch Goals (Optional)
- **Exact ICC (arc) integration:** Add `step_exact(const Pose2D&, const Twist2D&, double dt)` using the Instantaneous Center of Curvature formula when `|omega| > 1e-9` and compare its accuracy against `step_euler` for large `dt` (e.g., `dt = 0.5`).
- **Simple unit test binary:** Add a second executable in `CMakeLists.txt` (`kinematics_tests`) using `<cassert>` to automatically verify the test cases above.

---

## 5. Personal Notes

Sketched out a framework to run tests with CMake. To do that run ```ctest --test-dir build``` and optionally ```--output-on-failure```. 


*(Jot down gotchas, compiler flags you liked, or questions to revisit as you work through Week 1.)*
