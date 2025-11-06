#include "pipeline/FrameData.h"

namespace sdc {

int FrameData::next_frame_id_ = 0;

FrameData::FrameData()
    : frame_id(next_frame_id_++)
    , timestamp(std::chrono::system_clock::now()) {
}

void FrameData::setAttribute(const std::string& key, const std::string& value) {
    attributes[key] = value;
}

std::string FrameData::getAttribute(const std::string& key, const std::string& default_value) const {
    auto it = attributes.find(key);
    if (it != attributes.end()) {
        return it->second;
    }
    return default_value;
}

bool FrameData::hasAttribute(const std::string& key) const {
    return attributes.find(key) != attributes.end();
}

bool FrameData::hasImage() const {
    return !original_image.empty();
}

cv::Size FrameData::getImageSize() const {
    if (hasImage()) {
        return original_image.size();
    }
    return cv::Size(0, 0);
}

} // namespace sdc
