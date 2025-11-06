#pragma once

#include "pipeline/PipelineModule.h"
#include <string>

namespace sdc {

/**
 * @brief Module for saving processed images to disk
 *
 * Saves images with configurable frequency (e.g., every Nth frame).
 * Saves images to an "output" subdirectory within the run's log directory.
 */
class ImageSaver : public PipelineModule {
public:
    ImageSaver();
    ~ImageSaver() override = default;

    /**
     * @brief Initialize with output directory and save frequency
     * @param output_dir Output directory path (usually the run's log directory)
     * @param save_frequency Save every Nth frame (1 = save all frames)
     * @return true if successful
     */
    bool initializeWithConfig(const std::string& output_dir, int save_frequency = 1);

    bool initialize() override;
    bool process(FrameDataPtr frame_data) override;
    void cleanup() override;

    /**
     * @brief Get number of images saved
     */
    int getSavedCount() const { return saved_count_; }

private:
    std::string output_dir_;      // Base directory (log directory)
    std::string run_output_dir_;  // Output subdirectory within log directory
    int save_frequency_;
    int saved_count_;
    int frame_counter_;
};

} // namespace sdc
