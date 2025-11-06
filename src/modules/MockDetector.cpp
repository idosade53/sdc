#include "modules/MockDetector.h"
#include "logger/Logger.h"
#include <sstream>
#include <chrono>

namespace sdc {

MockDetector::MockDetector()
    : DetectorModule("MockDetector")
    , confidence_threshold_(0.5f)
    , min_detections_(1)
    , max_detections_(5)
    , rng_(std::chrono::steady_clock::now().time_since_epoch().count())
    , det_count_dist_(min_detections_, max_detections_) {
}

bool MockDetector::initializeWithConfig(const ConfigManager& config) {
    // Get detector parameters from config
    confidence_threshold_ = config.getModuleParamFloat("detector", "confidence_threshold", 0.5f);

    return initialize();
}

bool MockDetector::initialize() {
    LOG_INFO("Initializing MockDetector...");

    std::stringstream ss;
    ss << "MockDetector configuration:\n"
       << "  - Confidence threshold: " << confidence_threshold_ << "\n"
       << "  - Detections per frame: " << min_detections_ << "-" << max_detections_;
    LOG_INFO(ss.str());

    return true;
}

DetectionDataListPtr MockDetector::detect(FrameDataPtr frame_data) {
    if (!frame_data || frame_data->processed_image.empty()) {
        LOG_ERROR("MockDetector: Invalid frame data");
        return nullptr;
    }

    // Create detection list for this frame
    auto detection_list = std::make_shared<DetectionDataList>(
        frame_data->frame_id,
        frame_data->timestamp
    );

    cv::Size img_size = frame_data->processed_image.size();

    // Generate random number of detections
    int num_detections = det_count_dist_(rng_);

    // Create random detections
    std::uniform_int_distribution<int> x_dist(0, img_size.width - 100);
    std::uniform_int_distribution<int> y_dist(0, img_size.height - 100);
    std::uniform_int_distribution<int> w_dist(50, 150);
    std::uniform_int_distribution<int> h_dist(50, 150);
    std::uniform_real_distribution<float> conf_dist(confidence_threshold_, 1.0f);
    std::uniform_int_distribution<int> class_dist(0, 3);

    const std::vector<std::string> class_names = {"car", "person", "bicycle", "truck"};

    for (int i = 0; i < num_detections; ++i) {
        int x = x_dist(rng_);
        int y = y_dist(rng_);
        int w = w_dist(rng_);
        int h = h_dist(rng_);

        // Ensure bbox is within image bounds
        if (x + w > img_size.width) w = img_size.width - x;
        if (y + h > img_size.height) h = img_size.height - y;

        cv::Rect bbox(x, y, w, h);
        float confidence = conf_dist(rng_);
        int class_id = class_dist(rng_);
        std::string label = class_names[class_id];

        DetectionData det(bbox, confidence, class_id, label);
        detection_list->addDetection(det);
    }

    if (processed_frame_count_ == 0) {  // Log first frame
        std::stringstream ss;
        ss << "MockDetector: Generated " << num_detections << " detections for frame "
           << frame_data->frame_id;
        LOG_DEBUG(ss.str());
    }

    processed_frame_count_++;
    return detection_list;
}

void MockDetector::cleanup() {
    std::stringstream ss;
    ss << "MockDetector: Processed " << processed_frame_count_ << " frames";
    LOG_INFO(ss.str());
}

} // namespace sdc
