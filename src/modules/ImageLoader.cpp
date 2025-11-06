#include "modules/ImageLoader.h"
#include "utils/ImageUtils.h"
#include "logger/Logger.h"
#include <sstream>

namespace sdc {

ImageLoader::ImageLoader()
    : PipelineModule("ImageLoader")
    , current_index_(0) {
}

bool ImageLoader::initializeWithPath(const std::string& image_dir) {
    image_dir_ = image_dir;
    return initialize();
}

bool ImageLoader::initialize() {
    LOG_INFO("Initializing ImageLoader...");

    if (image_dir_.empty()) {
        LOG_ERROR("ImageLoader: Image directory not specified");
        return false;
    }

    // Get list of image files
    image_files_ = utils::ImageUtils::getImageFiles(image_dir_);

    if (image_files_.empty()) {
        LOG_ERROR("ImageLoader: No images found in directory: " + image_dir_);
        return false;
    }

    std::stringstream ss;
    ss << "ImageLoader: Found " << image_files_.size() << " images in " << image_dir_;
    LOG_INFO(ss.str());

    current_index_ = 0;
    return true;
}

bool ImageLoader::process(FrameDataPtr frame_data) {
    // This module generates data, so process() is not used
    // Use getNextFrame() instead
    return true;
}

FrameDataPtr ImageLoader::getNextFrame() {
    if (!hasMoreFrames()) {
        return nullptr;
    }

    std::string image_path = image_files_[current_index_];

    // Load image
    cv::Mat image = cv::imread(image_path, cv::IMREAD_COLOR);
    if (image.empty()) {
        std::stringstream ss;
        ss << "ImageLoader: Failed to load image: " << image_path;
        LOG_ERROR(ss.str());
        current_index_++;
        return nullptr;
    }

    // Create FrameData
    FrameDataPtr frame_data = std::make_shared<FrameData>();
    frame_data->original_image = image.clone();
    frame_data->processed_image = image.clone();
    frame_data->source_path = image_path;

    std::stringstream ss;
    ss << "ImageLoader: Loaded image " << (current_index_ + 1) << "/" << image_files_.size()
       << " - " << image_path << " (" << image.cols << "x" << image.rows << ")";
    LOG_DEBUG(ss.str());

    current_index_++;
    processed_frame_count_++;

    return frame_data;
}

bool ImageLoader::hasMoreFrames() const {
    return current_index_ < image_files_.size();
}

void ImageLoader::cleanup() {
    std::stringstream ss;
    ss << "ImageLoader: Processed " << processed_frame_count_ << " images";
    LOG_INFO(ss.str());
}

} // namespace sdc
