#include "Filesystem.h"

#include <cstdlib>
#include <filesystem>

#include "Utils.h"

using namespace yabs;

std::string yabs::os_path(std::initializer_list<std::string_view> path) {
    std::filesystem::path final_path;

    for(auto s : path)
        final_path /= s;

    return final_path;
}

bool yabs::run_cmd(const std::string& command, const std::filesystem::path& working_dir) {
    print_info("running `", command, "`");

    std::filesystem::path path_before = std::filesystem::current_path();
    std::filesystem::current_path(working_dir);

    int exit_code = std::system((command + SILENCE).c_str());

    std::filesystem::current_path(path_before);
    return exit_code == 0;
}
