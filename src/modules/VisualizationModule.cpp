#include "modules/VisualizationModule.h"
#include "logger/Logger.h"
#include <sstream>

namespace sdc {

VisualizationModule::VisualizationModule()
    : DetectionConsumerModule("VisualizationModule")
    , draw_boxes_(true)
    , draw_labels_(true)
    , line_thickness_(2)
    , font_scale_(0.5) {
}

bool VisualizationModule::initializeWithConfig(const ConfigManager& config) {
    // Get visualization parameters from config
    draw_boxes_ = config.getModuleParamBool("visualization", "draw_boxes", true);
    draw_labels_ = config.getModuleParamBool("visualization", "draw_labels", true);

    return initialize();
}

bool VisualizationModule::initialize() {
    LOG_INFO("Initializing VisualizationModule...");

    std::stringstream ss;
    ss << "VisualizationModule configuration:\n"
       << "  - Draw boxes: " << (draw_boxes_ ? "enabled" : "disabled") << "\n"
       << "  - Draw labels: " << (draw_labels_ ? "enabled" : "disabled");
    LOG_INFO(ss.str());

    return true;
}

bool VisualizationModule::processWithDetections(FrameDataPtr frame_data,
                                                 DetectionDataListPtr detections) {
    if (!frame_data || frame_data->processed_image.empty()) {
        LOG_ERROR("VisualizationModule: Invalid frame data");
        return false;
    }

    if (!detections || !detections->hasDetections()) {
        // No detections to visualize
        processed_frame_count_++;
        return true;
    }

    cv::Mat& img = frame_data->processed_image;

    // Draw each detection
    for (const auto& det : detections->getDetections()) {
        cv::Scalar color = getColorForClass(det.class_id);

        // Draw bounding box
        if (draw_boxes_) {
            cv::rectangle(img, det.bbox, color, line_thickness_);
        }

        // Draw label with confidence
        if (draw_labels_) {
            std::stringstream label_ss;
            label_ss << det.label << " " << std::fixed << std::setprecision(2) << det.confidence;
            std::string label = label_ss.str();

            int baseline = 0;
            cv::Size text_size = cv::getTextSize(label, cv::FONT_HERSHEY_SIMPLEX,
                                                  font_scale_, 1, &baseline);

            // Draw background for label
            cv::Point label_pos(det.bbox.x, det.bbox.y - text_size.height - 5);
            if (label_pos.y < 0) label_pos.y = det.bbox.y + text_size.height + 5;

            cv::rectangle(img,
                         cv::Point(label_pos.x, label_pos.y - text_size.height - 2),
                         cv::Point(label_pos.x + text_size.width, label_pos.y + 2),
                         color, cv::FILLED);

            // Draw text
            cv::putText(img, label, label_pos,
                       cv::FONT_HERSHEY_SIMPLEX, font_scale_,
                       cv::Scalar(255, 255, 255), 1);
        }
    }

    if (processed_frame_count_ == 0) {  // Log first frame
        std::stringstream ss;
        ss << "VisualizationModule: Drew " << detections->getDetectionCount()
           << " detections on frame " << frame_data->frame_id;
        LOG_DEBUG(ss.str());
    }

    processed_frame_count_++;
    return true;
}

void VisualizationModule::cleanup() {
    std::stringstream ss;
    ss << "VisualizationModule: Processed " << processed_frame_count_ << " frames";
    LOG_INFO(ss.str());
}

cv::Scalar VisualizationModule::getColorForClass(int class_id) {
    // Generate distinct colors for different classes
    const std::vector<cv::Scalar> colors = {
        cv::Scalar(255, 0, 0),      // Blue
        cv::Scalar(0, 255, 0),      // Green
        cv::Scalar(0, 0, 255),      // Red
        cv::Scalar(255, 255, 0),    // Cyan
        cv::Scalar(255, 0, 255),    // Magenta
        cv::Scalar(0, 255, 255),    // Yellow
        cv::Scalar(128, 0, 128),    // Purple
        cv::Scalar(255, 128, 0)     // Orange
    };

    return colors[class_id % colors.size()];
}

} // namespace sdc
