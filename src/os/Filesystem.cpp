#include "Filesystem.h"

#include <cstdlib>
#include <filesystem>

#include "Utils.h"

using namespace yabs;

std::filesystem::path yabs::os_path(std::initializer_list<std::filesystem::path> path) {
    std::filesystem::path final_path;

    for(const auto& s : path)
        final_path /= s;

    return final_path;
}

bool yabs::run_cmd(const std::string& command, const std::filesystem::path& working_dir, const std::string& silence_level) {
    print_info("running `", command, "`");

    std::filesystem::path path_before = std::filesystem::current_path();
    std::filesystem::current_path(working_dir);

    int exit_code = std::system((command + silence_level).c_str());

    std::filesystem::current_path(path_before);
    return exit_code == 0;
}

std::optional<std::ofstream> yabs::create_file(const std::filesystem::path& path) {
    std::ofstream file(path);
    if(!file) {
        return std::nullopt;
    }

    print_info("Created file `", path.string(), "`");
    return file;
}

bool yabs::create_file_with_content(const std::filesystem::path& path, const unsigned char* data, std::size_t data_len) {
    auto file = yabs::create_file(path);
    if(!file) return false;

    file->write(reinterpret_cast<const char*>(data), data_len);

    file->close();
    if (!*file) return false;

    return true;
}
