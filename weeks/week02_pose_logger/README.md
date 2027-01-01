# Week 2: Classes, RAII & Smart Pointers

**Core Concepts:** Constructors & destructors, member initializer lists, `const`-correctness, RAII, move semantics, `std::unique_ptr` / `std::shared_ptr`, and avoiding raw `new`/`delete`.  
**Hands-On Project:** Pose & Trajectory Logger — a C++ class that manages a file handle via RAII and logs simulated robot poses with timestamps, wired to a simulator using smart pointers.

---

## 1. Curated Readings

Work through these before implementing the `// TODO` stubs:

- **[LearnCpp.com](https://www.learncpp.com/)** (primary free reference):
  - **Classes, Constructors & `const`-Correctness:**
    - [Introduction to Classes](https://www.learncpp.com/cpp-tutorial/introduction-to-classes/)
    - [Const Class Objects and Const Member Functions](https://www.learncpp.com/cpp-tutorial/const-class-objects-and-const-member-functions/)
    - [Introduction to Constructors](https://www.learncpp.com/cpp-tutorial/introduction-to-constructors/)
    - [Constructor Member Initializer Lists](https://www.learncpp.com/cpp-tutorial/constructor-member-initializer-lists/)
    - [Introduction to Destructors](https://www.learncpp.com/cpp-tutorial/introduction-to-destructors/)
  - **RAII, Move Semantics & Smart Pointers:**
    - [Introduction to Smart Pointers and Move Semantics](https://learncpp.com/cpp-tutorial/introduction-to-smart-pointers-and-move-semantics/)
    - [Move Constructors and Move Assignment](https://www.learncpp.com/cpp-tutorial/move-constructors-and-move-assignment/)
    - [`std::unique_ptr`](https://learncpp.com/cpp-tutorial/std-unique_ptr/)
    - [`std::shared_ptr`](https://learncpp.com/cpp-tutorial/std-shared_ptr/)
    - [Circular Dependency Issues with `std::shared_ptr`, and `std::weak_ptr`](https://learncpp.com/cpp-tutorial/circular-dependency-issues-with-std-shared_ptr-and-std-weak_ptr/) *(good skim so you know the pitfall)*
- **[*A Tour of C++* (3rd Ed., Bjarne Stroustrup)](https://www.stroustrup.com/tour3.html)** *(optional companion)*:
  - Chapter 4 (Classes) & Chapter 5 (Essential Operations — copy, move, RAII).
- **Standard Library Lookup ([cppreference.com](https://en.cppreference.com/w/)):**
  - [`std::unique_ptr`](https://en.cppreference.com/w/cpp/memory/unique_ptr) & [`std::make_unique`](https://en.cppreference.com/w/cpp/memory/unique_ptr/make_unique)
  - [`std::shared_ptr`](https://en.cppreference.com/w/cpp/memory/shared_ptr) & [`std::make_shared`](https://en.cppreference.com/w/cpp/memory/shared_ptr/make_shared)
  - [`std::fopen`](https://en.cppreference.com/w/cpp/io/c/fopen), [`std::fprintf`](https://en.cppreference.com/w/cpp/io/c/fprintf), [`std::fflush`](https://en.cppreference.com/w/cpp/io/c/fflush), [`std::fclose`](https://en.cppreference.com/w/cpp/io/c/fclose)

---

## 2. Quick Study Notes

### RAII (Resource Acquisition Is Initialization)
In C++, every resource that must be released (files, heap memory, mutexes, sockets, Gazebo handles) should be owned by an object:
- **Acquire** the resource in the **constructor** (and throw an exception if acquisition fails so half-constructed invalid objects never exist).
- **Release** the resource in the **destructor** (`~ClassName()`), which C++ guarantees will run automatically when the object leaves scope—even on early `return` or thrown exceptions.

### Rule of Five vs. Rule of Zero
- **Rule of Five:** If a class directly owns a raw resource handle (like `std::FILE*` in `PoseLogger` for learning RAII), you must explicitly define or `= delete` its special member functions:
  1. Destructor (`~PoseLogger()`)
  2. Copy constructor (`= delete` here—copying a raw `FILE*` would cause a double-`fclose`!)
  3. Copy assignment (`= delete`)
  4. Move constructor (steal the `FILE*` and set `other.file_ = nullptr`)
  5. Move assignment (close your own file first, steal `other.file_`, null out `other.file_`)
- **Rule of Zero (preferred in everyday C++):** If every member of your class is already an RAII type (`std::string`, `std::vector`, `std::ofstream`, `std::unique_ptr`, `std::shared_ptr`), write **none** of the five—the compiler generates the right behavior automatically! Notice how `RobotSimulator` follows the Rule of Zero.

### `const` Member Functions
Marking a method `const` (e.g., `std::size_t entry_count() const;`) promises the compiler it will not mutate any member variables. Without that `const`, you **cannot** call the method on a `const PoseLogger&` parameter or `const` object.

### Smart Pointers Cheat Sheet
| Pointer Type | Ownership Model | How to Create | When to Use |
| :--- | :--- | :--- | :--- |
| `std::unique_ptr<T>` | Exclusive (1 owner, move-only) | `std::make_unique<T>(args...)` | **Default choice** for heap/polymorphic objects (e.g., `MotionModel`) |
| `std::shared_ptr<T>` | Shared (reference-counted) | `std::make_shared<T>(args...)` | Multiple subsystems genuinely share lifetime (e.g., a shared `PoseLogger`) |
| Raw `T*` or `T&` | Non-owning view/observer | `&obj` or `ptr.get()` | Passing an object to a function that just *uses* it without owning it |

*Never write raw `new` or `delete` in application code.*

---

## 3. Weekly Study Loop

### Day 1–2: Read & Compile the Starter
1. Skim the LearnCpp lessons on classes, destructors, and smart pointers.
2. Build and run the starter project and CTest suite out-of-source:
   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
   cmake --build build
   ./build/pose_logger_cli
   ctest --test-dir build --output-on-failure
   ```
3. Read `include/logger/pose_logger.hpp` and `include/logger/simulator.hpp` carefully to see how ownership flows (`std::unique_ptr` vs. `std::shared_ptr`, deleted copy, movable RAII).

### Day 3–4: Break & Modify Experiments
Try these small experiments (and revert afterward) to cement the compiler errors in muscle memory:
1. **Test deleted copy:** In `main.cpp`, try copying a `PoseLogger` by value (`PoseLogger copy = *logger;`). Read the `use of deleted function` error.
2. **Test `const`-correctness:** Write a helper `void print_stats(const PoseLogger& logger)` and try calling `logger.log(...)` inside it. Notice why `entry_count() const` compiles while `log(...)` does not.
3. **Test `unique_ptr` non-copyability:** Try passing `model` to `RobotSimulator` *without* `std::move(model)` and read the compiler diagnostic.
4. **Watch `shared_ptr::use_count()`:** Print `logger.use_count()` before creating `RobotSimulator`, while it's in scope, and after its `{ ... }` scope ends.

### Day 5–7: Build the Assignment
Implement all `// TODO(Week 2)` stubs in `src/pose_logger.cpp`, `src/simulator.cpp`, `src/main.cpp`, and `tests/test_pose_logger.cpp`.

---

## 4. Assignment: Pose & Trajectory Logger

### Architecture Overview
```text
main()
 ├── owns std::shared_ptr<PoseLogger>  (RAII wrapper around std::FILE*)
 └── creates RobotSimulator (in an inner scope)
       ├── shares std::shared_ptr<PoseLogger>
       └── exclusively owns std::unique_ptr<MotionModel> (CircularMotionModel)
```

### Required Tasks
1. **RAII File Handle in `PoseLogger` (`src/pose_logger.cpp`):**
   - **Constructor:** Open `file_path` for writing with `std::fopen(file_path.c_str(), "w")`. If it fails (`nullptr`), throw `std::runtime_error` with a helpful message including the path. Otherwise, write the CSV header line:
     ```text
     timestamp_s,x,y,theta
     ```
   - **Destructor (`~PoseLogger`):** If `file_ != nullptr`, flush and close it with `std::fclose(file_)` (and set `file_ = nullptr`). Never throw from a destructor!
   - **Move constructor & move assignment (`noexcept`):** Transfer `file_`, `file_path_`, and `entry_count_` from `other`, and leave `other.file_ = nullptr` and `other.entry_count_ = 0` so `other`'s destructor is a safe no-op. In move assignment, guard against self-assignment (`if (this == &other) return *this;`) and close any currently open `file_` before overwriting it.
   - **`log(double timestamp_s, const Pose2D& pose)`:** If `!is_open()`, throw `std::runtime_error` (or return cleanly—throwing on use-after-move catches bugs early). Write one formatted CSV row (`%.4f,%.6f,%.6f,%.6f\n`) and increment `entry_count_`.
   - **`flush()` & `const` getters:** Implement `flush()`, `is_open() const`, `entry_count() const`, and `file_path() const`.

2. **Smart Pointers & Polymorphism in `RobotSimulator` (`src/simulator.cpp`):**
   - **`CircularMotionModel::step(...) const`:** Advance a `Pose2D` forward by `dt` using `linear_vel_` and `angular_vel_` (Euler or exact arc—your choice!).
   - **`RobotSimulator` constructor:** Validate that `model` and `logger` are non-null (throw `std::invalid_argument` if null) and take ownership via `std::move` in the member initializer list.
   - **`RobotSimulator::run(double dt, int steps)`:** Start at `t = 0.0`, log the initial pose `(t = 0.0, pose_)`, then for each step `1..steps`, advance `pose_ = model_->step(pose_, dt)` and log `(step * dt, pose_)`.
   - **`RobotSimulator::current_pose() const`:** Return `pose_`.

3. **CLI Demo (`src/main.cpp`):**
   - Accept an optional output CSV path (default `"trajectory.csv"`), `dt` (default `0.1`), and `steps` (default `50`).
   - Create `logger` with `std::make_shared<PoseLogger>(output_path)` and `model` with `std::make_unique<CircularMotionModel>(0.5, 0.25)`.
   - Run `RobotSimulator` inside an inner `{ ... }` block, printing `logger.use_count()` inside and after the block so you can see reference counting in action.
   - Verify the generated CSV file on disk contains `steps + 1` data rows plus the header, cleanly flushed and closed by RAII.

4. **Unit Tests (`tests/test_pose_logger.cpp`):**
   - Verify RAII writes the header + logged rows and flushes/closes when the logger leaves scope (read the file back with `std::ifstream` to check!).
   - Verify move construction and move assignment transfer ownership cleanly (`moved_from.is_open() == false`, `moved_to.is_open() == true`, no double-close).
   - Verify opening an invalid path (e.g., `"/nonexistent_dir_xyz/out.csv"`) throws `std::runtime_error`.
   - Verify `RobotSimulator` logs the expected number of poses via `std::shared_ptr<PoseLogger>` and updates `current_pose()`.

### Stretch Goals (Optional)
- **Second `MotionModel`:** Add a `FigureEightModel` or `StraightLineModel` subclass of `MotionModel` and let a CLI flag pick which `std::unique_ptr<MotionModel>` to construct at runtime.
- **Rule of Zero refactor comparison:** Add a `PoseLoggerV2` (or branch) that replaces `std::FILE*` + custom Rule of Five with `std::unique_ptr<std::FILE, FileCloser>` (a custom deleter!) and notice how the destructor, move constructor, and move assignment all disappear!
- **Run under Valgrind or AddressSanitizer:** Compile with `-fsanitize=address,undefined` (or run `valgrind ./build/pose_logger_cli`) to verify zero memory leaks and zero undefined behavior.

---

## 5. Personal Notes

*(Jot down notes on RAII, move semantics, Valgrind/ASan output, or questions as you work through Week 2.)*
