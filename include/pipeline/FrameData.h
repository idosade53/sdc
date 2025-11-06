#pragma once

#include <opencv2/opencv.hpp>
#include <memory>
#include <string>
#include <map>
#include <vector>
#include <chrono>

namespace sdc {

/**
 * @brief FrameData - Main data container for frame/image information
 *
 * This class holds frame and image data for a single frame/sample:
 * - Original and processed images
 * - Metadata (timestamp, frame ID, source)
 * - Custom attributes for extensibility
 *
 * Note: Detection results are managed separately via DetectionDataList.
 */
class FrameData {
public:
    FrameData();
    ~FrameData() = default;

    // Image data
    cv::Mat original_image;      // Original input image
    cv::Mat processed_image;     // Processed/modified image

    // Metadata
    int frame_id;                           // Sequential frame number
    std::string source_path;                // Source file path
    std::chrono::system_clock::time_point timestamp;  // Frame timestamp

    // Custom attributes for extensibility
    std::map<std::string, std::string> attributes;

    // Attribute management
    void setAttribute(const std::string& key, const std::string& value);
    std::string getAttribute(const std::string& key, const std::string& default_value = "") const;
    bool hasAttribute(const std::string& key) const;

    // Image utilities
    bool hasImage() const;
    cv::Size getImageSize() const;

private:
    static int next_frame_id_;
};

// Type alias for shared pointer to FrameData
using FrameDataPtr = std::shared_ptr<FrameData>;

} // namespace sdc
