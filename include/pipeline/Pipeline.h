#pragma once

#include "pipeline/PipelineModule.h"
#include "pipeline/DetectionData.h"
#include "config/ConfigManager.h"
#include <vector>
#include <memory>
#include <string>
#include <map>

namespace sdc {

/**
 * @brief Main pipeline orchestrator
 *
 * Manages the execution of pipeline modules in sequence (push model).
 * Modules are executed in the order they are added.
 */
class Pipeline {
public:
    Pipeline();
    ~Pipeline();

    /**
     * @brief Add a processing module to the pipeline
     * @param module Shared pointer to pipeline module
     */
    void addModule(std::shared_ptr<PipelineModule> module);

    /**
     * @brief Initialize all modules
     * @return true if all modules initialized successfully
     */
    bool initialize();

    /**
     * @brief Process a single frame through all modules
     * @param frame_data Frame data to process
     * @return true if processing successful
     */
    bool processFrame(FrameDataPtr frame_data);

    /**
     * @brief Cleanup all modules
     */
    void cleanup();

    /**
     * @brief Get number of modules in pipeline
     */
    size_t getModuleCount() const { return modules_.size(); }

    /**
     * @brief Print pipeline configuration
     */
    void printPipelineInfo() const;

    /**
     * @brief Set detection data for a specific frame
     * @param frame_id Frame ID
     * @param detections Detection data for the frame
     */
    void setDetections(int frame_id, DetectionDataListPtr detections);

    /**
     * @brief Get detection data for a specific frame
     * @param frame_id Frame ID
     * @return Detection data, or nullptr if not found
     */
    DetectionDataListPtr getDetections(int frame_id) const;

    /**
     * @brief Clear detection data for a specific frame
     * @param frame_id Frame ID
     */
    void clearDetections(int frame_id);

private:
    std::vector<std::shared_ptr<PipelineModule>> modules_;
    std::map<int, DetectionDataListPtr> detection_map_;  // Keyed by frame_id
    bool initialized_;
};

} // namespace sdc
