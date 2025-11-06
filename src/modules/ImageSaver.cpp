#include "modules/ImageSaver.h"
#include "utils/ImageUtils.h"
#include "logger/Logger.h"
#include <sstream>
#include <iomanip>
#include <chrono>

namespace sdc {

ImageSaver::ImageSaver()
    : PipelineModule("ImageSaver")
    , save_frequency_(1)
    , saved_count_(0)
    , frame_counter_(0) {
}

bool ImageSaver::initializeWithConfig(const std::string& output_dir, int save_frequency) {
    output_dir_ = output_dir;
    save_frequency_ = save_frequency;
    return initialize();
}

bool ImageSaver::initialize() {
    LOG_INFO("Initializing ImageSaver...");

    if (output_dir_.empty()) {
        LOG_ERROR("ImageSaver: Output directory not specified");
        return false;
    }

    if (save_frequency_ < 1) {
        LOG_WARN("ImageSaver: Invalid save frequency, setting to 1");
        save_frequency_ = 1;
    }

    // Create "output" subdirectory within the provided directory (log directory)
    run_output_dir_ = output_dir_ + "/output";
    if (!utils::ImageUtils::createDirectory(run_output_dir_)) {
        LOG_ERROR("ImageSaver: Failed to create output directory");
        return false;
    }

    std::stringstream ss;
    ss << "ImageSaver: Output directory: " << run_output_dir_ << "\n"
       << "  - Save frequency: every " << save_frequency_ << " frame(s)";
    LOG_INFO(ss.str());

    saved_count_ = 0;
    frame_counter_ = 0;

    return true;
}

bool ImageSaver::process(FrameDataPtr frame_data) {
    if (!frame_data || frame_data->processed_image.empty()) {
        return false;
    }

    frame_counter_++;

    // Check if we should save this frame
    if (frame_counter_ % save_frequency_ != 0) {
        return true;  // Skip this frame, but return success
    }

    // Save the processed image
    std::string saved_path = utils::ImageUtils::saveImageWithTimestamp(
        frame_data->processed_image,
        run_output_dir_,
        "frame",
        frame_data->frame_id
    );

    if (!saved_path.empty()) {
        saved_count_++;
        processed_frame_count_++;

        if (saved_count_ % 10 == 0) {  // Log every 10th saved image
            std::stringstream ss;
            ss << "ImageSaver: Saved " << saved_count_ << " images";
            LOG_DEBUG(ss.str());
        }

        return true;
    } else {
        LOG_ERROR("ImageSaver: Failed to save image for frame " + std::to_string(frame_data->frame_id));
        return false;
    }
}

void ImageSaver::cleanup() {
    std::stringstream ss;
    ss << "ImageSaver: Saved " << saved_count_ << " images to " << run_output_dir_;
    LOG_INFO(ss.str());
}

} // namespace sdc
