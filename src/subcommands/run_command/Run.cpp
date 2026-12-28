#include "Run.h"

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
    print_todo("subcommand run not implemented\n");
    return false;

    if(!Build::execute()) {
        return false;
    }

    std::string executable_path = os_path({config.output_dir, config.output_name});
    if(!run_cmd(os_path({".", executable_path}))) {
        print_error("Application failed in runtime");
        return false;
    };

    return true;
}
