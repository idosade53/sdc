# Self-Driving Car Data Pipeline

A modular C++ pipeline for processing self-driving car data including images, videos, and sensor data. The pipeline provides a flexible framework for developing and testing perception algorithms step-by-step.

## Features

- **Modular Architecture**: Easy to add, remove, or modify processing modules
- **YAML Configuration**: Control pipeline behavior without recompiling
- **Multiple Input Sources**: Support for image directories and video files
- **Logging System**: Thread-safe logging with timestamped directories
- **Image Saving**: Configurable output with frequency control
- **Extensible Design**: Clean separation between modules for independent development

## Project Structure

```
sdc/
├── CMakeLists.txt              # Build configuration
├── config/
│   └── pipeline_config.yaml    # Pipeline configuration
├── data/
│   ├── input/                  # Input data directory
│   │   ├── images/            # Place PNG/JPG images here
│   │   └── videos/            # Place MP4/AVI videos here
│   └── output/                # Generated output (timestamped dirs)
├── logs/                       # Log files (timestamped dirs)
├── include/                    # Header files
│   ├── pipeline/              # Core pipeline classes
│   ├── modules/               # Processing modules
│   ├── config/                # Configuration management
│   ├── logger/                # Logging system
│   └── utils/                 # Utility functions
├── src/                       # Source files
│   ├── pipeline/
│   ├── modules/
│   ├── config/
│   ├── logger/
│   ├── utils/
│   └── main.cpp               # Application entry point
└── README.md
```

## Dependencies

### Required
- **C++17** compiler (GCC 7+, Clang 5+, MSVC 2017+)
- **CMake** 3.15 or higher
- **OpenCV** 4.x (for image/video processing)
- **yaml-cpp** (for YAML configuration parsing)

### Installing Dependencies

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install build-essential cmake
sudo apt install libopencv-dev
sudo apt install libyaml-cpp-dev
```

## Building the Project

### 1. Clone or navigate to the project directory
```bash
cd /home/ido/sdc
```

### 2. Create build directory
```bash
mkdir build
cd build
```

### 3. Configure with CMake
```bash
cmake ..
```

### 4. Build
```bash
make -j$(nproc)
```

The executable `sdc_pipeline` will be created in the `build` directory.

## Usage

### Preparing Input Data

Place your input data in the appropriate directory:

**For images:**
```bash
cp your_images/*.png data/input/images/
```

**For videos:**
```bash
cp your_video.mp4 data/input/videos/
```

### Configuration

Edit [config/pipeline_config.yaml](config/pipeline_config.yaml) to configure the pipeline:

```yaml
pipeline:
  log_level: "info"  # debug, info, warn, error

  input:
    type: "images"   # or "video"
    path: "data/input/images/"  # or path to video file

  output:
    save_images: true
    save_frequency: 1  # Save every Nth frame
    output_dir: "data/output"

  modules:
    preprocess:
      enabled: true
      resize_width: 640
      resize_height: 480

    detector:
      enabled: true
      confidence_threshold: 0.5

    visualization:
      enabled: true
      draw_boxes: true
      draw_labels: true
```

### Running the Pipeline

**With default config:**
```bash
./build/sdc_pipeline
```

**With custom config:**
```bash
./build/sdc_pipeline path/to/your_config.yaml
```

### Output

After running, you'll find:

1. **Logs**: `logs/<timestamp>/pipeline.log`
   - Contains detailed execution logs
   - Separate timestamped directory for each run

2. **Processed Images**: `data/output/<timestamp>/`
   - Visualized images with detections
   - Controlled by `save_frequency` in config

## Pipeline Modules

### Current Modules

1. **ImageLoader**: Loads PNG/JPG images from directory
2. **VideoLoader**: Loads frames from MP4/AVI video files
3. **PreprocessModule**: Resizes and preprocesses images
4. **MockDetector**: Generates random detections (placeholder for real detector)
5. **VisualizationModule**: Draws bounding boxes and labels
6. **ImageSaver**: Saves processed images with configurable frequency

### Module Execution Order

Modules are executed in the order they appear in the code:
1. Preprocess → 2. Detector → 3. Visualization → 4. Image Saver

### Enabling/Disabling Modules

Set `enabled: false` in the config to disable a module:

```yaml
modules:
  preprocess:
    enabled: false  # This module will be skipped
```

## Adding New Modules

To add a new processing module:

### 1. Create header file in `include/modules/YourModule.h`
```cpp
#pragma once
#include "pipeline/PipelineModule.h"

namespace sdc {

class YourModule : public PipelineModule {
public:
    YourModule();
    bool initialize() override;
    bool process(FrameDataPtr frame_data) override;
    void cleanup() override;
};

} // namespace sdc
```

### 2. Create implementation in `src/modules/YourModule.cpp`
```cpp
#include "modules/YourModule.h"
#include "logger/Logger.h"

namespace sdc {

YourModule::YourModule() : PipelineModule("YourModule") {}

bool YourModule::initialize() {
    LOG_INFO("Initializing YourModule...");
    return true;
}

bool YourModule::process(FrameDataPtr frame_data) {
    // Your processing logic here
    // Access image: frame_data->processed_image
    // Add detections: frame_data->addDetection(...)
    processed_frame_count_++;
    return true;
}

void YourModule::cleanup() {
    LOG_INFO("YourModule: Cleanup complete");
}

} // namespace sdc
```

### 3. Add to CMakeLists.txt
```cmake
set(SOURCES
    # ... existing sources ...
    src/modules/YourModule.cpp
)
```

### 4. Add to main.cpp
```cpp
#include "modules/YourModule.h"

// In main():
if (config.isModuleEnabled("your_module")) {
    auto your_module = std::make_shared<YourModule>();
    your_module->initializeWithConfig(config);
    pipeline.addModule(your_module);
}
```

### 5. Add to config YAML
```yaml
modules:
  your_module:
    enabled: true
    # your custom parameters
```

## Data Structures

### FrameData

The main data container shared between modules:

```cpp
class FrameData {
public:
    cv::Mat original_image;      // Original input image
    cv::Mat processed_image;     // Processed/modified image
    int frame_id;                // Sequential frame number
    std::string source_path;     // Source file path
    std::vector<Detection> detections;  // Detection results

    // Methods
    void addDetection(const Detection& det);
    bool hasDetections() const;
    size_t getDetectionCount() const;
};

// Use as: FrameDataPtr = std::shared_ptr<FrameData>
```

### Detection

Bounding box detection structure:

```cpp
struct Detection {
    cv::Rect bbox;           // Bounding box
    float confidence;        // Detection confidence
    int class_id;           // Class ID
    std::string label;      // Class label
};
```

## Advanced Usage

### Processing Video Files

Update config:
```yaml
input:
  type: "video"
  path: "data/input/videos/sample.mp4"
```

### Saving Every 10th Frame

```yaml
output:
  save_images: true
  save_frequency: 10  # Save every 10th frame
```

### Debug Logging

```yaml
pipeline:
  log_level: "debug"  # See detailed processing logs
```

## Performance

The pipeline processes frames sequentially in a single thread. Processing speed depends on:
- Input resolution
- Enabled modules
- Module complexity
- Hardware specifications

Example performance (on typical hardware):
- 640x480 images: ~30-50 FPS
- 1920x1080 images: ~10-20 FPS

## Future Enhancements

Planned features (as discussed):
- [ ] Multi-threaded async processing
- [ ] Sensor data loaders (LiDAR, RADAR)
- [ ] Real detection models (YOLO, etc.)
- [ ] Sensor fusion module
- [ ] Tracking module
- [ ] Unit tests

## Troubleshooting

### Build Issues

**OpenCV not found:**
```bash
# Specify OpenCV path manually
cmake -DOpenCV_DIR=/path/to/opencv/build ..
```

**yaml-cpp not found:**
```bash
# Install yaml-cpp from source
git clone https://github.com/jbeder/yaml-cpp.git
cd yaml-cpp && mkdir build && cd build
cmake .. && make && sudo make install
```

### Runtime Issues

**No images found:**
- Ensure images are in `data/input/images/`
- Check file extensions (.png, .jpg supported)

**Config file not found:**
- Run from project root directory, or
- Provide full path to config file

**Permission denied for logs/output:**
- Ensure write permissions for `logs/` and `data/output/`

## License

This project is provided as-is for educational and development purposes.

## Contributing

To contribute:
1. Follow the existing code style
2. Add appropriate logging
3. Update configuration if needed
4. Test with sample data
5. Update this README if adding features

## Contact

For questions or issues, please refer to the project documentation.
