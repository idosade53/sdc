#pragma once

#include "pipeline/PipelineModule.h"
#include <vector>
#include <string>

namespace sdc {

/**
 * @brief Module for loading images from a directory
 *
 * Loads PNG/JPG images from a specified directory and creates
 * FrameData objects for pipeline processing.
 */
class ImageLoader : public PipelineModule {
public:
    ImageLoader();
    ~ImageLoader() override = default;

    /**
     * @brief Initialize image loader with directory path
     * @param image_dir Directory containing images
     * @return true if successful
     */
    bool initializeWithPath(const std::string& image_dir);

    bool initialize() override;
    bool process(FrameDataPtr frame_data) override;
    void cleanup() override;

    /**
     * @brief Get next frame data
     * @return Shared pointer to frame data, nullptr if no more frames
     */
    FrameDataPtr getNextFrame();

    /**
     * @brief Check if more frames are available
     */
    bool hasMoreFrames() const;

    /**
     * @brief Get total number of images
     */
    size_t getTotalImages() const { return image_files_.size(); }

    /**
     * @brief Get current image index
     */
    size_t getCurrentIndex() const { return current_index_; }

private:
    std::string image_dir_;
    std::vector<std::string> image_files_;
    size_t current_index_;
};

} // namespace sdc
