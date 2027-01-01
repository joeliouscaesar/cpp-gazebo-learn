#include "logger/pose_logger.hpp"

#include <stdexcept>
#include <utility>

namespace logger {

PoseLogger::PoseLogger(std::string file_path)
    : file_path_(std::move(file_path)) {
    // TODO(Week 2):
    // 1. Open `file_path_` for writing using `std::fopen(file_path_.c_str(), "w")`.
    // 2. If `file_ == nullptr`, throw `std::runtime_error("Failed to open log file: " + file_path_)`.
    // 3. Write the CSV header: `std::fprintf(file_, "timestamp_s,x,y,theta\n");`.
}

PoseLogger::~PoseLogger() {
    // TODO(Week 2):
    // If `file_ != nullptr`, flush and close it with `std::fclose(file_)` and set `file_ = nullptr`.
    // Remember: destructors must NEVER throw exceptions.
}

PoseLogger::PoseLogger(PoseLogger&& other) noexcept
    : file_path_(std::move(other.file_path_)),
      file_(other.file_),
      entry_count_(other.entry_count_) {
    // TODO(Week 2):
    // Leave `other` in a valid, empty/closed state (`other.file_ = nullptr`, `other.entry_count_ = 0`)
    // so that `~PoseLogger()` on `other` will NOT double-close our file handle!
}

PoseLogger& PoseLogger::operator=(PoseLogger&& other) noexcept {
    // TODO(Week 2):
    // 1. Guard against self-assignment: `if (this == &other) { return *this; }`
    // 2. If `this->file_ != nullptr`, close it first so we don't leak our current file handle!
    // 3. Transfer `file_path_`, `file_`, and `entry_count_` from `other`.
    // 4. Reset `other.file_ = nullptr` and `other.entry_count_ = 0`.
    (void)other;
    return *this;
}

void PoseLogger::log(double timestamp_s, const Pose2D& pose) {
    // TODO(Week 2):
    // 1. If `!is_open()`, throw `std::runtime_error("Cannot log to a closed PoseLogger")`.
    // 2. Write one CSV row using `std::fprintf(file_, "%.4f,%.6f,%.6f,%.6f\n", ...)`.
    // 3. Increment `entry_count_`.
    (void)timestamp_s;
    (void)pose;
}

void PoseLogger::flush() {
    // TODO(Week 2): If `file_ != nullptr`, call `std::fflush(file_)`.
}

bool PoseLogger::is_open() const {
    return file_ != nullptr;
}

std::size_t PoseLogger::entry_count() const {
    return entry_count_;
}

const std::string& PoseLogger::file_path() const {
    return file_path_;
}

}  // namespace logger
