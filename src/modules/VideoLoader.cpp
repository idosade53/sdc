#include "modules/VideoLoader.h"
#include "logger/Logger.h"
#include <sstream>

namespace sdc {

VideoLoader::VideoLoader()
    : PipelineModule("VideoLoader")
    , total_frames_(0)
    , current_frame_index_(0)
    , fps_(0.0) {
}

VideoLoader::~VideoLoader() {
    if (video_capture_.isOpened()) {
        video_capture_.release();
    }
}

bool VideoLoader::initializeWithPath(const std::string& video_path) {
    video_path_ = video_path;
    return initialize();
}

bool VideoLoader::initialize() {
    LOG_INFO("Initializing VideoLoader...");

    if (video_path_.empty()) {
        LOG_ERROR("VideoLoader: Video path not specified");
        return false;
    }

    // Open video file
    video_capture_.open(video_path_);
    if (!video_capture_.isOpened()) {
        LOG_ERROR("VideoLoader: Failed to open video file: " + video_path_);
        return false;
    }

    // Get video properties
    total_frames_ = static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_COUNT));
    fps_ = video_capture_.get(cv::CAP_PROP_FPS);
    int width = static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_HEIGHT));

    std::stringstream ss;
    ss << "VideoLoader: Opened video: " << video_path_ << "\n"
       << "  - Frames: " << total_frames_ << "\n"
       << "  - FPS: " << fps_ << "\n"
       << "  - Resolution: " << width << "x" << height;
    LOG_INFO(ss.str());

    current_frame_index_ = 0;
    return true;
}

bool VideoLoader::process(FrameDataPtr frame_data) {
    // This module generates data, so process() is not used
    // Use getNextFrame() instead
    return true;
}

FrameDataPtr VideoLoader::getNextFrame() {
    if (!hasMoreFrames()) {
        return nullptr;
    }

    cv::Mat frame;
    if (!video_capture_.read(frame)) {
        LOG_WARN("VideoLoader: Failed to read frame");
        return nullptr;
    }

    if (frame.empty()) {
        LOG_WARN("VideoLoader: Empty frame read");
        return nullptr;
    }

    // Create FrameData
    FrameDataPtr frame_data = std::make_shared<FrameData>();
    frame_data->original_image = frame.clone();
    frame_data->processed_image = frame.clone();

    std::stringstream source_ss;
    source_ss << video_path_ << " [frame " << current_frame_index_ << "]";
    frame_data->source_path = source_ss.str();

    if (current_frame_index_ % 100 == 0) {  // Log every 100 frames
        std::stringstream ss;
        ss << "VideoLoader: Frame " << current_frame_index_ << "/" << total_frames_
           << " (" << frame.cols << "x" << frame.rows << ")";
        LOG_DEBUG(ss.str());
    }

    current_frame_index_++;
    processed_frame_count_++;

    return frame_data;
}

bool VideoLoader::hasMoreFrames() const {
    if (!video_capture_.isOpened()) {
        return false;
    }
    return current_frame_index_ < total_frames_;
}

cv::Size VideoLoader::getFrameSize() const {
    if (!video_capture_.isOpened()) {
        return cv::Size(0, 0);
    }
    int width = static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_WIDTH));
    int height = static_cast<int>(video_capture_.get(cv::CAP_PROP_FRAME_HEIGHT));
    return cv::Size(width, height);
}

void VideoLoader::cleanup() {
    if (video_capture_.isOpened()) {
        video_capture_.release();
    }

    std::stringstream ss;
    ss << "VideoLoader: Processed " << processed_frame_count_ << " frames";
    LOG_INFO(ss.str());
}

} // namespace sdc
