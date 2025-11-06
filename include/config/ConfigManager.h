#pragma once

#include <string>
#include <memory>
#include <vector>
#include <yaml-cpp/yaml.h>

namespace sdc {

/**
 * @brief Configuration manager for YAML-based pipeline configuration
 *
 * Loads and provides access to pipeline configuration including:
 * - Module enable/disable settings
 * - Module-specific parameters
 * - Input/output settings
 * - Logging settings
 */
class ConfigManager {
public:
    ConfigManager();
    ~ConfigManager() = default;

    /**
     * @brief Load configuration from YAML file
     * @param config_path Path to YAML configuration file
     * @return true if successful, false otherwise
     */
    bool load(const std::string& config_path);

    /**
     * @brief Check if configuration is loaded
     */
    bool isLoaded() const { return loaded_; }

    /**
     * @brief Get input type (video/images)
     */
    std::string getInputType() const;

    /**
     * @brief Get input path based on input type
     * @return Path to images directory or video file depending on input type
     */
    std::string getInputPath() const;

    /**
     * @brief Get images path
     */
    std::string getImagesPath() const;

    /**
     * @brief Get videos path
     */
    std::string getVideosPath() const;

    /**
     * @brief Check if image saving is enabled
     */
    bool isSaveImagesEnabled() const;

    /**
     * @brief Get image save frequency
     */
    int getSaveFrequency() const;

    /**
     * @brief Get log level
     */
    std::string getLogLevel() const;

    /**
     * @brief Check if a module is enabled
     * @param module_name Module name (e.g., "preprocess", "detector")
     */
    bool isModuleEnabled(const std::string& module_name) const;

    /**
     * @brief Get module-specific parameter as int
     */
    int getModuleParamInt(const std::string& module_name,
                          const std::string& param_name,
                          int default_value = 0) const;

    /**
     * @brief Get module-specific parameter as float
     */
    float getModuleParamFloat(const std::string& module_name,
                              const std::string& param_name,
                              float default_value = 0.0f) const;

    /**
     * @brief Get module-specific parameter as string
     */
    std::string getModuleParamString(const std::string& module_name,
                                     const std::string& param_name,
                                     const std::string& default_value = "") const;

    /**
     * @brief Get module-specific parameter as bool
     */
    bool getModuleParamBool(const std::string& module_name,
                            const std::string& param_name,
                            bool default_value = false) const;

    /**
     * @brief Get boolean by comparing config string value with expected value
     * @param path Vector of keys to navigate config hierarchy (e.g., {"pipeline", "input", "type"})
     * @param expected_value String value to compare against
     * @param default_value Default value if path doesn't exist or error occurs
     * @return true if config value matches expected_value (case-insensitive), false otherwise
     *
     * Example: getBoolByStringMatch({"pipeline", "input", "type"}, "video", true)
     * Returns true if config["pipeline"]["input"]["type"] == "video", otherwise default_value
     */
    bool getBoolByStringMatch(const std::vector<std::string>& path,
                              const std::string& expected_value,
                              bool default_value = false) const;

    /**
     * @brief Check if input type is video
     * @return true if input type is "video", false otherwise (defaults to false)
     */
    bool isInputTypeVideo() const;

    /**
     * @brief Print configuration to console (for debugging)
     */
    void printConfig() const;

private:
    YAML::Node config_;
    bool loaded_;
    std::string config_path_;
};

} // namespace sdc
