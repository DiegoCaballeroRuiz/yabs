#include "New.h"
#include "Utils.h"

#include <filesystem>

using namespace yabs;

New::New() 
    : Init("yabs new")
{}

bool New::init(Args& args) {
    return Init::init(args);
}

bool New::execute() {
    if(help || dir_name == "--help") {
        print_usage();
        return true;
    }

    // Check if directory already exists
    if(std::filesystem::exists(dir_name)) {
        print_error("File `", dir_name, "` already exists");
        return false;
    }

    // Create directory with name `dir_name`
    std::filesystem::create_directory(dir_name);

    // Move on to the init functionality
    return Init::execute();
}
