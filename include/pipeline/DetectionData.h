#pragma once

#include <opencv2/opencv.hpp>
#include <memory>
#include <string>
#include <vector>
#include <chrono>

namespace sdc {

/**
 * @brief Detection structure for a single detected object
 *
 * Contains bounding box, confidence score, class information,
 * and optional tracking ID for multi-frame tracking.
 */
struct DetectionData {
    cv::Rect bbox;           // Bounding box coordinates
    float confidence;        // Detection confidence score [0.0, 1.0]
    int class_id;           // Class identifier
    std::string label;      // Human-readable class label
    int track_id;           // Optional tracking ID (-1 if not tracked)

    DetectionData(const cv::Rect& box, float conf, int cls_id,
                  const std::string& lbl, int trk_id = -1)
        : bbox(box), confidence(conf), class_id(cls_id),
          label(lbl), track_id(trk_id) {}
};

/**
 * @brief Container for multiple detections from a single frame
 *
 * This class holds all detection results for a single frame,
 * along with metadata linking it to the source frame.
 * The frame_id allows synchronization with FrameData.
 */
class DetectionDataList {
public:
    /**
     * @brief Constructor
     * @param frame_id Frame ID matching the source FrameData
     * @param timestamp Timestamp of when detections were generated
     */
    DetectionDataList(int frame_id, std::chrono::system_clock::time_point timestamp);
    ~DetectionDataList() = default;

    /**
     * @brief Add a detection to the list
     * @param detection Detection to add
     */
    void addDetection(const DetectionData& detection);

    /**
     * @brief Get all detections
     * @return Reference to detection vector
     */
    const std::vector<DetectionData>& getDetections() const { return detections_; }

    /**
     * @brief Get mutable access to detections (for modification)
     * @return Mutable reference to detection vector
     */
    std::vector<DetectionData>& getDetections() { return detections_; }

    /**
     * @brief Check if any detections exist
     * @return true if detections exist, false otherwise
     */
    bool hasDetections() const;

    /**
     * @brief Get number of detections
     * @return Number of detections
     */
    size_t getDetectionCount() const;

    /**
     * @brief Clear all detections
     */
    void clear();

    /**
     * @brief Get frame ID this detection list corresponds to
     * @return Frame ID
     */
    int getFrameId() const { return frame_id_; }

    /**
     * @brief Get timestamp when detections were generated
     * @return Timestamp
     */
    std::chrono::system_clock::time_point getTimestamp() const { return timestamp_; }

private:
    std::vector<DetectionData> detections_;   // List of detections
    int frame_id_;                            // Corresponding frame ID
    std::chrono::system_clock::time_point timestamp_;  // Generation timestamp
};

// Type alias for shared pointer to DetectionDataList
using DetectionDataListPtr = std::shared_ptr<DetectionDataList>;

} // namespace sdc
