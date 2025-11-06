#pragma once

#include "pipeline/DetectorModule.h"
#include "config/ConfigManager.h"
#include <random>

namespace sdc {

/**
 * @brief Mock object detector for testing pipeline
 *
 * Generates random bounding box detections for testing purposes.
 * This is a placeholder until real detection models are integrated.
 */
class MockDetector : public DetectorModule {
public:
    MockDetector();
    ~MockDetector() override = default;

    /**
     * @brief Initialize with configuration
     * @param config Configuration manager
     * @return true if successful
     */
    bool initializeWithConfig(const ConfigManager& config);

    bool initialize() override;
    DetectionDataListPtr detect(FrameDataPtr frame_data) override;
    void cleanup() override;

private:
    float confidence_threshold_;
    int min_detections_;
    int max_detections_;
    std::mt19937 rng_;
    std::uniform_int_distribution<int> det_count_dist_;
};

} // namespace sdc
