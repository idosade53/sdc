#include "modules/PreprocessModule.h"
#include "logger/Logger.h"
#include "utils/ImageUtils.h"
#include <sstream>

namespace sdc {

PreprocessModule::PreprocessModule()
    : PipelineModule("PreprocessModule")
    , resize_width_(640)
    , resize_height_(480)
    , do_resize_(true) {
}

bool PreprocessModule::initializeWithConfig(const ConfigManager& config) {
    // Get preprocessing parameters from config
    resize_width_ = config.getModuleParamInt("preprocess", "resize_width", 640);
    resize_height_ = config.getModuleParamInt("preprocess", "resize_height", 480);
    do_resize_ = (resize_width_ > 0 && resize_height_ > 0);

    return initialize();
}

bool PreprocessModule::initialize() {
    LOG_INFO("Initializing PreprocessModule...");

    std::stringstream ss;
    ss << "PreprocessModule configuration:\n"
       << "  - Resize: " << (do_resize_ ? "enabled" : "disabled");
    if (do_resize_) {
        ss << " (" << resize_width_ << "x" << resize_height_ << ")";
    }
    LOG_INFO(ss.str());

    return true;
}

bool PreprocessModule::process(FrameDataPtr frame_data) {
    if (!frame_data || frame_data->processed_image.empty()) {
        LOG_ERROR("PreprocessModule: Invalid frame data");
        return false;
    }

    cv::Mat processed = frame_data->processed_image;

    // Resize if enabled
    if (do_resize_) {
        cv::Size current_size = processed.size();
        if (current_size.width != resize_width_ || current_size.height != resize_height_) {
            // Calculate scale factor based on width
            double scale = static_cast<double>(resize_width_) / current_size.width;
            utils::ImageUtils::resizeByScale(processed, processed, scale);

            if (processed_frame_count_ == 0) {  // Log first frame
                std::stringstream ss;
                ss << "PreprocessModule: Resizing from "
                   << current_size.width << "x" << current_size.height
                   << " to " << processed.cols << "x" << processed.rows
                   << " (scale: " << scale << ")";
                LOG_DEBUG(ss.str());
            }
        }
    }

    // Update processed image
    frame_data->processed_image = processed;

    processed_frame_count_++;
    return true;
}

void PreprocessModule::cleanup() {
    std::stringstream ss;
    ss << "PreprocessModule: Processed " << processed_frame_count_ << " frames";
    LOG_INFO(ss.str());
}

} // namespace sdc
