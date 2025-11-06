#pragma once

#include "pipeline/DetectionConsumerModule.h"
#include "config/ConfigManager.h"

namespace sdc {

/**
 * @brief Module for visualizing detection results
 *
 * Draws bounding boxes and labels on images for visualization.
 */
class VisualizationModule : public DetectionConsumerModule {
public:
    VisualizationModule();
    ~VisualizationModule() override = default;

    /**
     * @brief Initialize with configuration
     * @param config Configuration manager
     * @return true if successful
     */
    bool initializeWithConfig(const ConfigManager& config);

    bool initialize() override;
    bool processWithDetections(FrameDataPtr frame_data,
                               DetectionDataListPtr detections) override;
    void cleanup() override;

private:
    bool draw_boxes_;
    bool draw_labels_;
    int line_thickness_;
    float font_scale_;

    cv::Scalar getColorForClass(int class_id);
};

} // namespace sdc
