#pragma once

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <sstream>

namespace sdc {

/**
 * @brief Log levels
 */
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARN = 2,
    ERROR = 3
};

/**
 * @brief Thread-safe logger with timestamp-based directories
 *
 * Creates a new log directory for each run with timestamp.
 * Supports multiple log levels and thread-safe logging.
 */
class Logger {
public:
    /**
     * @brief Get singleton instance
     */
    static Logger& getInstance();

    /**
     * @brief Initialize logger with base log directory
     * @param base_log_dir Base directory for logs (default: "logs")
     * @param min_level Minimum log level to record (default: INFO)
     * @return true if initialization successful
     */
    bool initialize(const std::string& base_log_dir = "logs",
                    LogLevel min_level = LogLevel::INFO);

    /**
     * @brief Log a message
     * @param level Log level
     * @param message Message to log
     */
    void log(LogLevel level, const std::string& message);

    /**
     * @brief Convenience methods for different log levels
     */
    void debug(const std::string& message);
    void info(const std::string& message);
    void warn(const std::string& message);
    void error(const std::string& message);

    /**
     * @brief Get current log directory path
     */
    const std::string& getLogDirectory() const { return log_dir_; }

    /**
     * @brief Set minimum log level
     */
    void setMinLevel(LogLevel level) { min_level_ = level; }

    /**
     * @brief Close log file
     */
    void close();

    // Delete copy constructor and assignment operator
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

private:
    Logger();
    ~Logger();

    std::string createTimestampDirectory(const std::string& base_dir);
    std::string getCurrentTimestamp();
    std::string logLevelToString(LogLevel level);
    void log_internal(LogLevel level, const std::string& message);

    std::string log_dir_;
    std::string log_file_path_;
    std::ofstream log_file_;
    LogLevel min_level_;
    std::mutex mutex_;
    bool initialized_;
};

// Convenience macros
#define LOG_DEBUG(msg) sdc::Logger::getInstance().debug(msg)
#define LOG_INFO(msg) sdc::Logger::getInstance().info(msg)
#define LOG_WARN(msg) sdc::Logger::getInstance().warn(msg)
#define LOG_ERROR(msg) sdc::Logger::getInstance().error(msg)

} // namespace sdc
