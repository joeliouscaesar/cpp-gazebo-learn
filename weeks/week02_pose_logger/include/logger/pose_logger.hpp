#pragma once

#include <cstddef>
#include <cstdio>
#include <string>

namespace logger {

/// 2D robot pose in the world frame (meters, meters, radians).
struct Pose2D {
    double x = 0.0;
    double y = 0.0;
    double theta = 0.0;
};

/// RAII wrapper around a C file handle (`std::FILE*`) that writes robot poses to a CSV file.
///
/// Key Week 2 concepts practiced here:
///   - Resource acquisition in constructor (throws on failure)
///   - Deterministic cleanup in destructor (flushes & closes automatically)
///   - Rule of Five: non-copyable (prevents double-close), movable (transfers ownership)
///   - const-correct getter methods
class PoseLogger {
public:
    /// Open `file_path` for writing and write the CSV header (`timestamp_s,x,y,theta\n`).
    /// Throws `std::runtime_error` if the file cannot be opened.
    explicit PoseLogger(std::string file_path);

    /// Flush and close the underlying file handle if currently open.
    ~PoseLogger();

    // Non-copyable: copying a raw std::FILE* would lead to a double-close bug.
    PoseLogger(const PoseLogger&) = delete;
    PoseLogger& operator=(const PoseLogger&) = delete;

    // Movable: transfers ownership of the file handle and leaves `other` closed/empty.
    PoseLogger(PoseLogger&& other) noexcept;
    PoseLogger& operator=(PoseLogger&& other) noexcept;

    /// Append one timestamped pose row to the CSV file and increment entry_count_.
    /// Throws `std::runtime_error` if the logger is not open (e.g. after being moved-from).
    void log(double timestamp_s, const Pose2D& pose);

    /// Flush buffered file output to disk.
    void flush();

    // const-correct read-only observers
    bool is_open() const;
    std::size_t entry_count() const;
    const std::string& file_path() const;

private:
    std::string file_path_;
    std::FILE* file_ = nullptr;
    std::size_t entry_count_ = 0;
};

}  // namespace logger
