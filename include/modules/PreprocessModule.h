#pragma once

#include "pipeline/PipelineModule.h"
#include "config/ConfigManager.h"

namespace sdc {

/**
 * @brief Module for image preprocessing
 *
 * Performs image preprocessing operations such as:
 * - Resizing
 * - Color space conversion
 * - Normalization
 */
class PreprocessModule : public PipelineModule {
public:
    PreprocessModule();
    ~PreprocessModule() override = default;

    /**
     * @brief Initialize with configuration
     * @param config Configuration manager
     * @return true if successful
     */
    bool initializeWithConfig(const ConfigManager& config);

    bool initialize() override;
    bool process(FrameDataPtr frame_data) override;
    void cleanup() override;

private:
    int resize_width_;
    int resize_height_;
    bool do_resize_;
};

} // namespace sdc
