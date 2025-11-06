#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

namespace sdc {
namespace utils {

/**
 * @brief Utility functions for image operations
 */
class ImageUtils {
public:
    /**
     * @brief Save image to file
     * @param image Image to save
     * @param file_path Output file path
     * @return true if successful
     */
    static bool saveImage(const cv::Mat& image, const std::string& file_path);

    /**
     * @brief Save image with timestamp in filename
     * @param image Image to save
     * @param output_dir Output directory
     * @param prefix Filename prefix
     * @param frame_id Frame ID to include in filename
     * @return Saved file path, empty string if failed
     */
    static std::string saveImageWithTimestamp(const cv::Mat& image,
                                               const std::string& output_dir,
                                               const std::string& prefix,
                                               int frame_id);

    /**
     * @brief Create directory (including parent directories)
     * @param dir_path Directory path
     * @return true if directory exists or was created successfully
     */
    static bool createDirectory(const std::string& dir_path);

    /**
     * @brief Get list of image files in directory
     * @param dir_path Directory path
     * @param extensions File extensions to filter (e.g., {".png", ".jpg"})
     * @return Vector of image file paths
     */
    static std::vector<std::string> getImageFiles(
        const std::string& dir_path,
        const std::vector<std::string>& extensions = {".png", ".jpg", ".jpeg", ".bmp"});

    /**
     * @brief Check if file exists
     * @param file_path File path
     * @return true if file exists
     */
    static bool fileExists(const std::string& file_path);

    /**
     * @brief Resize image while maintaining aspect ratio
     * @param image Input image
     * @param target_width Target width
     * @param target_height Target height
     * @param output Output resized image
     */
    static void resizeKeepAspect(const cv::Mat& image,
                                 int target_width,
                                 int target_height,
                                 cv::Mat& output);

    /**
     * @brief Resize image by applying uniform scale factor
     * @param input Input image
     * @param output Output resized image
     * @param scale Scale factor to apply to both width and height
     */
    static void resizeByScale(const cv::Mat& input,
                             cv::Mat& output,
                             double scale);

    /**
     * @brief Generate timestamp string for filenames
     * @return Timestamp string (format: YYYYMMDD_HHMMSS_mmm)
     */
    static std::string getTimestampString();
};

} // namespace utils
} // namespace sdc
