#include "config/ConfigManager.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>

namespace sdc {

ConfigManager::ConfigManager()
    : loaded_(false) {
}

bool ConfigManager::load(const std::string& config_path) {
    try {
        config_path_ = config_path;
        YAML::Node root = YAML::LoadFile(config_path);

        // Store the pipeline node directly since all our accessors expect it
        config_ = root["pipeline"];
        loaded_ = true;
        std::cout << "Configuration loaded from: " << config_path << std::endl;

        return true;
    } catch (const YAML::Exception& e) {
        std::cerr << "Failed to load config file: " << config_path << std::endl;
        std::cerr << "Error: " << e.what() << std::endl;
        loaded_ = false;
        return false;
    }
}

std::string ConfigManager::getInputType() const {
    if (!loaded_) return "";
    try {
        return config_["input"]["type"].as<std::string>();
    } catch (const YAML::Exception&) {
        return "images";  // default
    }
}

std::string ConfigManager::getInputPath() const {
    if (!loaded_) return "";

    // Return the appropriate path based on input type
    std::string input_type = getInputType();
    if (input_type == "video") {
        return getVideosPath();
    } else {
        return getImagesPath();
    }
}

std::string ConfigManager::getImagesPath() const {
    if (!loaded_) return "";
    try {
        return config_["input"]["images_path"].as<std::string>();
    } catch (const YAML::Exception&) {
        return "data/input/images/";  // default
    }
}

std::string ConfigManager::getVideosPath() const {
    if (!loaded_) return "";
    try {
        return config_["input"]["videos_path"].as<std::string>();
    } catch (const YAML::Exception&) {
        return "";
    }
}

bool ConfigManager::isSaveImagesEnabled() const {
    if (!loaded_) return false;
    try {
        return config_["output"]["save_images"].as<bool>();
    } catch (const YAML::Exception& e) {
        std::cerr << "ERROR: Failed to read save_images: " << e.what() << std::endl;
        return false;
    }
}

int ConfigManager::getSaveFrequency() const {
    if (!loaded_) return 1;
    try {
        return config_["output"]["save_frequency"].as<int>();
    } catch (const YAML::Exception&) {
        return 1;
    }
}

std::string ConfigManager::getLogLevel() const {
    if (!loaded_) return "info";
    try {
        return config_["log_level"].as<std::string>();
    } catch (const YAML::Exception&) {
        return "info";
    }
}

bool ConfigManager::isModuleEnabled(const std::string& module_name) const {
    if (!loaded_) return false;
    try {
        return config_["modules"][module_name]["enabled"].as<bool>();
    } catch (const YAML::Exception& e) {
        std::cerr << "ERROR: Failed to read module '" << module_name << "' enabled status: " << e.what() << std::endl;
        return false;
    }
}

int ConfigManager::getModuleParamInt(const std::string& module_name,
                                     const std::string& param_name,
                                     int default_value) const {
    if (!loaded_) return default_value;
    try {
        return config_["modules"][module_name][param_name].as<int>();
    } catch (const YAML::Exception&) {
        return default_value;
    }
}

float ConfigManager::getModuleParamFloat(const std::string& module_name,
                                         const std::string& param_name,
                                         float default_value) const {
    if (!loaded_) return default_value;
    try {
        return config_["modules"][module_name][param_name].as<float>();
    } catch (const YAML::Exception&) {
        return default_value;
    }
}

std::string ConfigManager::getModuleParamString(const std::string& module_name,
                                                const std::string& param_name,
                                                const std::string& default_value) const {
    if (!loaded_) return default_value;
    try {
        return config_["modules"][module_name][param_name].as<std::string>();
    } catch (const YAML::Exception&) {
        return default_value;
    }
}

bool ConfigManager::getModuleParamBool(const std::string& module_name,
                                       const std::string& param_name,
                                       bool default_value) const {
    if (!loaded_) return default_value;
    try {
        return config_["modules"][module_name][param_name].as<bool>();
    } catch (const YAML::Exception&) {
        return default_value;
    }
}

bool ConfigManager::getBoolByStringMatch(const std::vector<std::string>& path,
                                         const std::string& expected_value,
                                         bool default_value) const {
    // Return default if config not loaded
    if (!loaded_) return default_value;

    // Return default if path is empty
    if (path.empty()) return default_value;

    try {
        // Navigate through the path hierarchy
        YAML::Node current = config_;
        for (const auto& key : path) {
            if (!current[key]) {
                // Path doesn't exist in config
                return default_value;
            }
            current = current[key];
        }

        // Try to get the value as string
        std::string config_value = current.as<std::string>();

        // Case-insensitive comparison
        // Convert both strings to lowercase for comparison
        std::string config_lower = config_value;
        std::string expected_lower = expected_value;

        std::transform(config_lower.begin(), config_lower.end(),
                      config_lower.begin(),
                      [](unsigned char c) { return std::tolower(c); });

        std::transform(expected_lower.begin(), expected_lower.end(),
                      expected_lower.begin(),
                      [](unsigned char c) { return std::tolower(c); });

        return config_lower == expected_lower;

    } catch (const YAML::Exception&) {
        // Any YAML error (type conversion, missing key, etc.)
        return default_value;
    } catch (const std::exception&) {
        // Any other error
        return default_value;
    }
}

bool ConfigManager::isInputTypeVideo() const {
    return getBoolByStringMatch({"pipeline", "input", "type"}, "video", false);
}

void ConfigManager::printConfig() const {
    if (!loaded_) {
        std::cout << "Configuration not loaded" << std::endl;
        return;
    }

    std::cout << "\n========== Configuration ==========" << std::endl;
    std::cout << "Input Type: " << getInputType() << std::endl;
    std::cout << "Input Path: " << getInputPath() << std::endl;
    std::cout << "Save Images: " << (isSaveImagesEnabled() ? "Yes" : "No") << std::endl;
    std::cout << "Save Frequency: " << getSaveFrequency() << std::endl;
    std::cout << "Log Level: " << getLogLevel() << std::endl;
    std::cout << "==================================\n" << std::endl;
}

} // namespace sdc
