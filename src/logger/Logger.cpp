#include "logger/Logger.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <sys/stat.h>
#include <sys/types.h>

namespace sdc {

Logger::Logger()
    : min_level_(LogLevel::INFO)
    , initialized_(false) {
}

Logger::~Logger() {
    close();
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

bool Logger::initialize(const std::string& base_log_dir, LogLevel min_level) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (initialized_) {
        return true;
    }

    min_level_ = min_level;

    // Create timestamp-based log directory
    log_dir_ = createTimestampDirectory(base_log_dir);
    if (log_dir_.empty()) {
        std::cerr << "Failed to create log directory" << std::endl;
        return false;
    }

    // Create log file
    log_file_path_ = log_dir_ + "/pipeline.log";
    log_file_.open(log_file_path_, std::ios::out | std::ios::app);
    if (!log_file_.is_open()) {
        std::cerr << "Failed to open log file: " << log_file_path_ << std::endl;
        return false;
    }

    initialized_ = true;

    // Log initialization (use log_internal since we already hold the lock)
    log_internal(LogLevel::INFO, "Logger initialized. Log directory: " + log_dir_);
    return true;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (!initialized_ || level < min_level_) {
        return;
    }

    std::lock_guard<std::mutex> lock(mutex_);
    log_internal(level, message);
}

void Logger::log_internal(LogLevel level, const std::string& message) {
    // This method assumes the mutex is already locked
    std::string timestamp = getCurrentTimestamp();
    std::string level_str = logLevelToString(level);

    std::ostringstream log_entry;
    log_entry << "[" << timestamp << "] "
              << "[" << level_str << "] "
              << message;

    std::string entry = log_entry.str();

    // Write to file
    if (log_file_.is_open()) {
        log_file_ << entry << std::endl;
        log_file_.flush();
    }

    // Also print to console
    std::cout << entry << std::endl;
}

void Logger::debug(const std::string& message) {
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) {
    log(LogLevel::INFO, message);
}

void Logger::warn(const std::string& message) {
    log(LogLevel::WARN, message);
}

void Logger::error(const std::string& message) {
    log(LogLevel::ERROR, message);
}

void Logger::close() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (log_file_.is_open()) {
        log_file_.close();
    }
    initialized_ = false;
}

std::string Logger::createTimestampDirectory(const std::string& base_dir) {
    // Create base directory if it doesn't exist
    mkdir(base_dir.c_str(), 0755);

    // Create timestamp subdirectory using Israel timezone
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);

    // Convert to Israel time (UTC+2/UTC+3 depending on DST)
    // Set timezone to Asia/Jerusalem
    setenv("TZ", "Asia/Jerusalem", 1);
    tzset();

    std::stringstream ss;
    ss << base_dir << "/"
       << std::put_time(std::localtime(&time_t), "%Y_%m_%d-%H_%M_%S");

    std::string dir_path = ss.str();

    if (mkdir(dir_path.c_str(), 0755) != 0) {
        // Directory might already exist, which is okay
        // Or it might be an error - we'll try to use it anyway
    }

    return dir_path;
}

std::string Logger::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S")
       << "." << std::setfill('0') << std::setw(3) << ms.count();

    return ss.str();
}

std::string Logger::logLevelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG: return "DEBUG";
        case LogLevel::INFO:  return "INFO ";
        case LogLevel::WARN:  return "WARN ";
        case LogLevel::ERROR: return "ERROR";
        default:              return "UNKNOWN";
    }
}

} // namespace sdc
