#pragma once

#include "pipeline/FrameData.h"
#include "logger/Logger.h"
#include <string>
#include <memory>

namespace sdc {

/**
 * @brief Abstract base class for all pipeline modules
 *
 * All pipeline processing modules must inherit from this class
 * and implement the process() method. Modules maintain state
 * between frames and can be enabled/disabled via configuration.
 */
class PipelineModule {
public:
    /**
     * @brief Constructor
     * @param module_name Name identifier for the module
     */
    explicit PipelineModule(const std::string& module_name);
    virtual ~PipelineModule() = default;

    /**
     * @brief Initialize the module (called once before processing)
     * @return true if initialization successful, false otherwise
     */
    virtual bool initialize() = 0;

    /**
     * @brief Process a single frame
     * @param frame_data Shared pointer to frame data
     * @return true if processing successful, false otherwise
     */
    virtual bool process(FrameDataPtr frame_data) = 0;

    /**
     * @brief Cleanup resources (called once after processing)
     */
    virtual void cleanup() = 0;

    /**
     * @brief Get module name
     */
    const std::string& getName() const { return module_name_; }

    /**
     * @brief Check if module is enabled
     */
    bool isEnabled() const { return enabled_; }

    /**
     * @brief Enable/disable the module
     */
    void setEnabled(bool enabled) { enabled_ = enabled; }

    /**
     * @brief Get processing statistics
     */
    int getProcessedFrameCount() const { return processed_frame_count_; }

protected:
    std::string module_name_;
    bool enabled_;
    int processed_frame_count_;
    Logger& logger_;  // Reference to singleton logger instance
};

} // namespace sdc
