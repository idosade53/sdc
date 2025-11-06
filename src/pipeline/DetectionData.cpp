#include "pipeline/DetectionData.h"

namespace sdc {

DetectionDataList::DetectionDataList(int frame_id,
                                     std::chrono::system_clock::time_point timestamp)
    : frame_id_(frame_id)
    , timestamp_(timestamp) {
}

void DetectionDataList::addDetection(const DetectionData& detection) {
    detections_.push_back(detection);
}

bool DetectionDataList::hasDetections() const {
    return !detections_.empty();
}

size_t DetectionDataList::getDetectionCount() const {
    return detections_.size();
}

void DetectionDataList::clear() {
    detections_.clear();
}

} // namespace sdc
