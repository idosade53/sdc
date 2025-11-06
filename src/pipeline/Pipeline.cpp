#include "pipeline/Pipeline.h"
#include "pipeline/DetectorModule.h"
#include "pipeline/DetectionConsumerModule.h"
#include "logger/Logger.h"
#include <sstream>

namespace sdc {

Pipeline::Pipeline()
    : initialized_(false) {
}

Pipeline::~Pipeline() {
    cleanup();
}

void Pipeline::addModule(std::shared_ptr<PipelineModule> module) {
    if (module) {
        modules_.push_back(module);
        LOG_INFO("Pipeline: Added module: " + module->getName());
    }
}

bool Pipeline::initialize() {
    LOG_INFO("Initializing pipeline...");

    if (modules_.empty()) {
        LOG_ERROR("Pipeline: No modules added to pipeline");
        return false;
    }

    // Initialize each module
    for (auto& module : modules_) {
        if (module->isEnabled()) {
            if (!module->initialize()) {
                LOG_ERROR("Pipeline: Failed to initialize module: " + module->getName());
                return false;
            }
        } else {
            LOG_INFO("Pipeline: Module disabled, skipping initialization: " + module->getName());
        }
    }

    initialized_ = true;
    LOG_INFO("Pipeline: Initialization complete");
    printPipelineInfo();

    return true;
}

bool Pipeline::processFrame(FrameDataPtr frame_data) {
    if (!initialized_) {
        LOG_ERROR("Pipeline: Pipeline not initialized");
        return false;
    }

    if (!frame_data) {
        LOG_ERROR("Pipeline: Invalid frame data");
        return false;
    }

    // Log frame processing start
    std::stringstream ss;
    ss << "Processing frame_id=" << frame_data->frame_id;
    LOG_DEBUG(ss.str());

    // Process through each enabled module
    for (auto& module : modules_) {
        if (!module->isEnabled()) {
            continue;
        }

        // Check if this is a detector module
        auto detector = std::dynamic_pointer_cast<DetectorModule>(module);
        if (detector) {
            // Call detect() and store results
            DetectionDataListPtr detections = detector->detect(frame_data);
            if (detections) {
                setDetections(frame_data->frame_id, detections);
            } else {
                std::stringstream ss;
                ss << "Pipeline: Detector module " << module->getName()
                   << " failed to detect on frame " << frame_data->frame_id;
                LOG_ERROR(ss.str());
                return false;
            }
            continue;
        }

        // Check if this is a detection consumer module
        auto consumer = std::dynamic_pointer_cast<DetectionConsumerModule>(module);
        if (consumer) {
            // Set current detections for this frame
            DetectionDataListPtr detections = getDetections(frame_data->frame_id);
            consumer->setCurrentDetections(detections);
        }

        // Call standard process() method
        if (!module->process(frame_data)) {
            std::stringstream ss;
            ss << "Pipeline: Module " << module->getName()
               << " failed to process frame " << frame_data->frame_id;
            LOG_ERROR(ss.str());
            return false;
        }
    }

    // Clean up detection data for this frame to prevent memory leak
    clearDetections(frame_data->frame_id);

    return true;
}

void Pipeline::cleanup() {
    if (!initialized_) {
        return;
    }

    LOG_INFO("Cleaning up pipeline...");

    for (auto& module : modules_) {
        if (module->isEnabled()) {
            module->cleanup();
        }
    }

    initialized_ = false;
    LOG_INFO("Pipeline: Cleanup complete");
}

void Pipeline::printPipelineInfo() const {
    std::stringstream ss;
    ss << "\n========== Pipeline Configuration ==========\n";
    ss << "Total modules: " << modules_.size() << "\n";
    ss << "Enabled modules:\n";

    for (const auto& module : modules_) {
        if (module->isEnabled()) {
            ss << "  - " << module->getName() << "\n";
        }
    }

    ss << "============================================\n";
    LOG_INFO(ss.str());
}

void Pipeline::setDetections(int frame_id, DetectionDataListPtr detections) {
    detection_map_[frame_id] = detections;
}

DetectionDataListPtr Pipeline::getDetections(int frame_id) const {
    auto it = detection_map_.find(frame_id);
    if (it != detection_map_.end()) {
        return it->second;
    }
    return nullptr;
}

void Pipeline::clearDetections(int frame_id) {
    detection_map_.erase(frame_id);
}

} // namespace sdc
