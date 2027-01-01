#include "Run.h"

#include <filesystem>

#include "Utils.h"
#include "Filesystem.h"

using namespace yabs;

Run::Run() 
    : Build("yabs run") 
{}

bool Run::init(Args& args) {
    return Build::init(args);
}

bool Run::execute() {
    if(!Build::execute()) {
        return false;
    }

    const BuildConfig& config = task_configuration.at("default");
    std::filesystem::path executable_path = os_path({config.output_dir, config.output_name}).string() + EXECUTABLE_EXTENSION;
    if(!run_cmd(os_path({".", executable_path}).string(), std::filesystem::current_path(), yabs::NO_SILENCE)) {
        print_error("Application failed in runtime");
        return false;
    };

    return true;
}
