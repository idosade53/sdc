#pragma once

#include "pipeline/PipelineModule.h"
#include "pipeline/DetectionData.h"

namespace sdc {

/**
 * @brief Abstract base class for detector modules
 *
 * DetectorModule extends PipelineModule to provide a specialized interface
 * for modules that produce detection results. Detectors implement the detect()
 * method which returns a DetectionDataListPtr containing all detections for the frame.
 *
 * The process() method is implemented to maintain pipeline compatibility.
 * The Pipeline class will call detect() directly for DetectorModule instances.
 */
class DetectorModule : public PipelineModule {
public:
    explicit DetectorModule(const std::string& module_name)
        : PipelineModule(module_name) {}

    virtual ~DetectorModule() = default;

    /**
     * @brief Detect objects in the frame
     * @param frame_data Input frame data to process
     * @return DetectionDataListPtr containing all detections, or nullptr on failure
     */
    virtual DetectionDataListPtr detect(FrameDataPtr frame_data) = 0;

    /**
     * @brief Process implementation for pipeline compatibility
     *
     * This default implementation calls detect() but discards the result.
     * The Pipeline class should call detect() directly instead.
     *
     * @param frame_data Input frame data to process
     * @return true if detection successful, false otherwise
     */
    bool process(FrameDataPtr frame_data) override {
        DetectionDataListPtr detections = detect(frame_data);
        return detections != nullptr;
    }
};

} // namespace sdc
