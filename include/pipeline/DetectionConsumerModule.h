#pragma once

#include "pipeline/PipelineModule.h"
#include "pipeline/DetectionData.h"

namespace sdc {

// Forward declaration
class Pipeline;

/**
 * @brief Abstract base class for modules that consume detection data
 *
 * DetectionConsumerModule extends PipelineModule to provide a specialized interface
 * for modules that need access to detection results. These modules implement the
 * processWithDetections() method which receives both frame data and detections.
 *
 * The process() method is overridden to retrieve detections from the pipeline context.
 * The Pipeline class will set the current detections before calling process().
 */
class DetectionConsumerModule : public PipelineModule {
public:
    explicit DetectionConsumerModule(const std::string& module_name)
        : PipelineModule(module_name)
        , current_detections_(nullptr) {}

    virtual ~DetectionConsumerModule() = default;

    /**
     * @brief Process frame with detection data
     * @param frame_data Input frame data
     * @param detections Detection data for this frame (may be nullptr)
     * @return true if processing successful, false otherwise
     */
    virtual bool processWithDetections(FrameDataPtr frame_data,
                                       DetectionDataListPtr detections) = 0;

    /**
     * @brief Process implementation for pipeline compatibility
     *
     * This implementation uses the current_detections_ set by the pipeline
     * and calls processWithDetections().
     *
     * @param frame_data Input frame data to process
     * @return true if processing successful, false otherwise
     */
    bool process(FrameDataPtr frame_data) override {
        return processWithDetections(frame_data, current_detections_);
    }

    /**
     * @brief Set current detections (called by Pipeline)
     * @param detections Detection data for current frame
     */
    void setCurrentDetections(DetectionDataListPtr detections) {
        current_detections_ = detections;
    }

private:
    DetectionDataListPtr current_detections_;
};

} // namespace sdc
