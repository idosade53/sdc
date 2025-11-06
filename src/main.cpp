#include "pipeline/Pipeline.h"
#include "pipeline/FrameData.h"
#include "config/ConfigManager.h"
#include "logger/Logger.h"
#include "modules/ImageLoader.h"
#include "modules/VideoLoader.h"
#include "modules/ImageSaver.h"
#include "modules/PreprocessModule.h"
#include "modules/MockDetector.h"
#include "modules/VisualizationModule.h"

#include <iostream>
#include <memory>
#include <chrono>

using namespace sdc;

/**
 * @brief Convert log level string to enum
 */
LogLevel parseLogLevel(const std::string& level_str) {
    if (level_str == "debug") return LogLevel::DEBUG;
    if (level_str == "info") return LogLevel::INFO;
    if (level_str == "warn") return LogLevel::WARN;
    if (level_str == "error") return LogLevel::ERROR;
    return LogLevel::INFO;
}

/**
 * @brief Initialize configuration
 * @param config_path Path to configuration file
 * @param config Reference to ConfigManager to initialize
 * @return true if successful, false otherwise
 */
bool initConfig(const std::string& config_path, ConfigManager& config) {
    if (!config.load(config_path)) {
        std::cerr << "Failed to load configuration from: " << config_path << std::endl;
        return false;
    }
    return true;
}

/**
 * @brief Initialize logger
 * @param config Reference to loaded ConfigManager
 * @return true if successful, false otherwise
 */
bool initLogger(const ConfigManager& config) {
    LogLevel log_level = parseLogLevel(config.getLogLevel());
    if (!Logger::getInstance().initialize("logs", log_level)) {
        std::cerr << "Failed to initialize logger" << std::endl;
        return false;
    }
    return true;
}

/**
 * @brief Initialize pipeline with configuration
 * @param config Reference to loaded ConfigManager
 * @param pipeline Reference to Pipeline to initialize
 * @param image_loader Shared pointer to image loader (output)
 * @param video_loader Shared pointer to video loader (output)
 * @param is_video Flag indicating if input is video (output)
 * @return true if successful, false otherwise
 */
bool init(const ConfigManager& config,
          Pipeline& pipeline,
          std::shared_ptr<ImageLoader>& image_loader,
          std::shared_ptr<VideoLoader>& video_loader,
          bool& is_video) {

    LOG_INFO("========== Starting Pipeline ==========");
    config.printConfig();

    // Determine input type
    std::string input_type = config.getInputType();
    std::string input_path = config.getInputPath();

    // Create data loader based on input type
    is_video = (input_type == "video");

    if (is_video) {
        video_loader = std::make_shared<VideoLoader>();
        if (!video_loader->initializeWithPath(input_path)) {
            LOG_ERROR("Failed to initialize video loader");
            return false;
        }
    } else {
        image_loader = std::make_shared<ImageLoader>();
        if (!image_loader->initializeWithPath(input_path)) {
            LOG_ERROR("Failed to initialize image loader");
            return false;
        }
    }

    // Create and add processing modules
    // 1. Preprocess module
    if (config.isModuleEnabled("preprocess")) {
        auto preprocess = std::make_shared<PreprocessModule>();
        preprocess->initializeWithConfig(config);
        pipeline.addModule(preprocess);
    }

    // 2. Detector module
    if (config.isModuleEnabled("detector")) {
        auto detector = std::make_shared<MockDetector>();
        detector->initializeWithConfig(config);
        pipeline.addModule(detector);
    }

    // 3. Visualization module
    if (config.isModuleEnabled("visualization")) {
        auto visualization = std::make_shared<VisualizationModule>();
        visualization->initializeWithConfig(config);
        pipeline.addModule(visualization);
    }

    // 4. Image saver module
    if (config.isSaveImagesEnabled()) {
        auto saver = std::make_shared<ImageSaver>();
        // Use the logger's run directory for output
        std::string output_dir = Logger::getInstance().getLogDirectory();
        saver->initializeWithConfig(output_dir, config.getSaveFrequency());
        pipeline.addModule(saver);
    }

    // Initialize pipeline
    if (!pipeline.initialize()) {
        LOG_ERROR("Failed to initialize pipeline");
        return false;
    }

    return true;
}

/**
 * @brief Process frames through the pipeline
 * @param pipeline Reference to initialized Pipeline
 * @param image_loader Shared pointer to image loader
 * @param video_loader Shared pointer to video loader
 * @param is_video Flag indicating if input is video
 */
void process(Pipeline& pipeline,
             std::shared_ptr<ImageLoader>& image_loader,
             std::shared_ptr<VideoLoader>& video_loader,
             bool is_video) {

    // Process frames
    LOG_INFO("========== Processing Frames ==========");
    auto start_time = std::chrono::high_resolution_clock::now();

    int total_frames = 0;
    int successful_frames = 0;

    while (true) {
        // Get next frame
        FrameDataPtr frame_data;
        if (is_video) {
            if (!video_loader->hasMoreFrames()) break;
            frame_data = video_loader->getNextFrame();
        } else {
            if (!image_loader->hasMoreFrames()) break;
            frame_data = image_loader->getNextFrame();
        }

        if (!frame_data) {
            LOG_WARN("Failed to load frame, skipping...");
            continue;
        }

        total_frames++;

        // Process frame through pipeline
        if (pipeline.processFrame(frame_data)) {
            successful_frames++;
        } else {
            LOG_WARN("Failed to process frame " + std::to_string(frame_data->frame_id));
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // Cleanup
    pipeline.cleanup();
    if (is_video) {
        video_loader->cleanup();
    } else {
        image_loader->cleanup();
    }

    // Print statistics
    LOG_INFO("========== Processing Complete ==========");
    std::stringstream stats;
    stats << "Statistics:\n"
          << "  - Total frames: " << total_frames << "\n"
          << "  - Successful: " << successful_frames << "\n"
          << "  - Failed: " << (total_frames - successful_frames) << "\n"
          << "  - Processing time: " << duration.count() << " ms\n"
          << "  - Average FPS: " << std::fixed << std::setprecision(2)
          << (total_frames * 1000.0 / duration.count());
    LOG_INFO(stats.str());

    LOG_INFO("Log directory: " + Logger::getInstance().getLogDirectory());
}

/**
 * @brief Main application entry point
 */
int main(int argc, char** argv) {
    // Default config path
    std::string config_path = "config/pipeline_config.yaml";

    // Parse command line arguments
    if (argc > 1) {
        config_path = argv[1];
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "  Self-Driving Car Data Pipeline" << std::endl;
    std::cout << "========================================\n" << std::endl;

    // Initialize configuration
    ConfigManager config;
    if (!initConfig(config_path, config)) {
        std::cerr << "Usage: " << argv[0] << " [config_file.yaml]" << std::endl;
        return 1;
    }

    // Initialize logger
    if (!initLogger(config)) {
        return 1;
    }

    // Initialize pipeline and loaders
    Pipeline pipeline;
    std::shared_ptr<ImageLoader> image_loader;
    std::shared_ptr<VideoLoader> video_loader;
    bool is_video = config.getBoolByStringMatch({"pipeline", "input", "type"}, "video", false);
    bool init_success = init(config, pipeline, image_loader, video_loader, is_video);
    if (!init_success) {
        Logger::getInstance().close();
        return 1;
    }

    // Process frames
    process(pipeline, image_loader, video_loader, is_video);

    // Cleanup and exit
    Logger::getInstance().close();

    std::cout << "\n========================================" << std::endl;
    std::cout << "  Pipeline execution completed!" << std::endl;
    std::cout << "========================================\n" << std::endl;

    return 0;
}
