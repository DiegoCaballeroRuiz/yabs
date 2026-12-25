#include "Filesystem.h"
#include <cstdlib>
#include <filesystem>

using namespace yabs;

bool yabs::run_cmd(const std::string& command, const std::filesystem::path& working_dir) {
    std::filesystem::path path_before = std::filesystem::current_path();
    std::filesystem::current_path(working_dir);

    int exit_code = std::system(command.c_str());

    std::filesystem::current_path(path_before);
    return exit_code == 0;
}
