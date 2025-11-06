#include "pipeline/PipelineModule.h"

namespace sdc {

PipelineModule::PipelineModule(const std::string& module_name)
    : module_name_(module_name)
    , enabled_(true)
    , processed_frame_count_(0)
    , logger_(Logger::getInstance()) {
}

} // namespace sdc
