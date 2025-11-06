#include "utils/ImageUtils.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <chrono>

namespace sdc {
namespace utils {

bool ImageUtils::saveImage(const cv::Mat& image, const std::string& file_path) {
    if (image.empty()) {
        return false;
    }

    try {
        return cv::imwrite(file_path, image);
    } catch (const cv::Exception& e) {
        return false;
    }
}

std::string ImageUtils::saveImageWithTimestamp(const cv::Mat& image,
                                                const std::string& output_dir,
                                                const std::string& prefix,
                                                int frame_id) {
    if (image.empty()) {
        return "";
    }

    // Create output directory if it doesn't exist
    if (!createDirectory(output_dir)) {
        return "";
    }

    // Generate filename with frame ID only
    std::stringstream ss;
    ss << output_dir << "/"
       << prefix << "_"
       << std::setfill('0') << std::setw(6) << frame_id << ".png";

    std::string file_path = ss.str();

    if (saveImage(image, file_path)) {
        return file_path;
    }

    return "";
}

bool ImageUtils::createDirectory(const std::string& dir_path) {
    struct stat info;

    if (stat(dir_path.c_str(), &info) == 0) {
        if (info.st_mode & S_IFDIR) {
            return true;  // Directory already exists
        }
        return false;  // Path exists but is not a directory
    }

    // Create directory (including parents)
    std::string path = dir_path;
    std::string current_path;

    for (size_t i = 0; i < path.length(); ++i) {
        if (path[i] == '/' || i == path.length() - 1) {
            if (i == path.length() - 1 && path[i] != '/') {
                current_path += path[i];
            }

            if (!current_path.empty() && current_path != "/") {
                if (stat(current_path.c_str(), &info) != 0) {
                    if (mkdir(current_path.c_str(), 0755) != 0) {
                        return false;
                    }
                }
            }

            if (i < path.length() - 1) {
                current_path += path[i];
            }
        } else {
            current_path += path[i];
        }
    }

    return true;
}

std::vector<std::string> ImageUtils::getImageFiles(
    const std::string& dir_path,
    const std::vector<std::string>& extensions) {

    std::vector<std::string> image_files;

    DIR* dir = opendir(dir_path.c_str());
    if (!dir) {
        return image_files;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;

        // Skip . and ..
        if (filename == "." || filename == "..") {
            continue;
        }

        // Check extension
        bool has_valid_extension = false;
        for (const auto& ext : extensions) {
            if (filename.length() >= ext.length() &&
                filename.substr(filename.length() - ext.length()) == ext) {
                has_valid_extension = true;
                break;
            }
        }

        if (has_valid_extension) {
            std::string full_path = dir_path + "/" + filename;
            image_files.push_back(full_path);
        }
    }

    closedir(dir);

    // Sort files alphabetically
    std::sort(image_files.begin(), image_files.end());

    return image_files;
}

bool ImageUtils::fileExists(const std::string& file_path) {
    struct stat info;
    return stat(file_path.c_str(), &info) == 0;
}

void ImageUtils::resizeKeepAspect(const cv::Mat& image,
                                  int target_width,
                                  int target_height,
                                  cv::Mat& output) {
    if (image.empty()) {
        return;
    }

    int orig_width = image.cols;
    int orig_height = image.rows;

    float aspect_ratio = static_cast<float>(orig_width) / orig_height;
    float target_aspect = static_cast<float>(target_width) / target_height;

    int new_width, new_height;

    if (aspect_ratio > target_aspect) {
        // Width is the limiting factor
        new_width = target_width;
        new_height = static_cast<int>(target_width / aspect_ratio);
    } else {
        // Height is the limiting factor
        new_height = target_height;
        new_width = static_cast<int>(target_height * aspect_ratio);
    }

    cv::resize(image, output, cv::Size(new_width, new_height));
}

void ImageUtils::resizeByScale(const cv::Mat& input,
                               cv::Mat& output,
                               double scale) {
    if (input.empty() || scale <= 0.0) {
        output = input.clone();
        return;
    }

    int new_width = static_cast<int>(input.cols * scale);
    int new_height = static_cast<int>(input.rows * scale);

    cv::resize(input, output, cv::Size(new_width, new_height));
}

std::string ImageUtils::getTimestampString() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y%m%d_%H%M%S")
       << "_" << std::setfill('0') << std::setw(3) << ms.count();

    return ss.str();
}

} // namespace utils
} // namespace sdc
