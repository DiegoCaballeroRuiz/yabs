#include "Clean.h"
#include "Check.h"
#include "Utils.h"
#include <filesystem>

using namespace yabs;


Clean::Clean() 
    : Check("yabs clean"), build_dir(".yabs") 
{}

bool Clean::init(Args& args) {
    parser.register_flag("--build-dir", &build_dir, "directory where the build files are written (.yabs by default)");
    return Check::init(args);
}

bool Clean::execute() {
    if(help) {
        print_usage();
        return true;
    }

    if(!Check::execute()) {
        return false;
    }

    for(auto& [name, config] : task_configuration) {
        if(std::filesystem::exists(config.output_dir)) {
            if(std::filesystem::remove_all(config.output_dir) == -1) {
                print_error("Failed to remove directory `", config.output_dir, "`");
                return false;
            }
            print_info("Removed directory `", config.output_dir.string(), "`");
        }
    }

    if(std::filesystem::exists(build_dir)) {
        if(std::filesystem::remove_all(build_dir) == -1) {
            print_error("Failed to remove directory `", build_dir, "`");
            return false;
        }
        print_info("Removed directory `", build_dir, "`");
    }

    return true;
}
