#pragma once

#include "pipeline/PipelineModule.h"
#include <opencv2/opencv.hpp>
#include <string>

namespace sdc {

/**
 * @brief Module for loading frames from video files
 *
 * Loads frames sequentially from MP4/AVI video files and creates
 * FrameData objects for pipeline processing.
 */
class VideoLoader : public PipelineModule {
public:
    VideoLoader();
    ~VideoLoader() override;

    /**
     * @brief Initialize video loader with video file path
     * @param video_path Path to video file
     * @return true if successful
     */
    bool initializeWithPath(const std::string& video_path);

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
     * @brief Get total number of frames
     */
    int getTotalFrames() const { return total_frames_; }

    /**
     * @brief Get current frame index
     */
    int getCurrentFrameIndex() const { return current_frame_index_; }

    /**
     * @brief Get video FPS
     */
    double getFPS() const { return fps_; }

    /**
     * @brief Get video dimensions
     */
    cv::Size getFrameSize() const;

private:
    /**
     * @brief Load video file and retrieve properties
     * @return true if video loaded successfully
     */
    bool loadVideo();

    std::string video_path_;
    cv::VideoCapture video_capture_;
    int total_frames_;
    int current_frame_index_;
    double fps_;
};

} // namespace sdc
