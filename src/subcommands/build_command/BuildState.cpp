 #include "BuildState.h"

#include <filesystem>
#include <optional>
#include <sstream>

using namespace yabs;

BuildState::BuildState(const BuildConfig& config)
    : remaining_source_files(), include_dirs()
{
    for(auto dir : config.include_dirs) {
        if(dir.options.recursive) append_include_recursive(dir.path);
        else include_dirs.push_back(dir.path);
    }

    for(auto dir : config.src_dirs)
        append_src(dir.path, dir.options.recursive);
}

std::optional<std::filesystem::path> BuildState::pop_source_file() {
    if(remaining_source_files.empty()) return std::nullopt;

    std::filesystem::path file = remaining_source_files.back();
    remaining_source_files.pop_back();
    return file;
}

std::string BuildState::include(bool windows_style) const {
    std::stringstream ss;
    std::string include_flag = windows_style ? "/I" : "-I";

    for(const std::filesystem::path& file : include_dirs) 
        ss << include_flag << file.string() << " ";

    return ss.str();
}

void BuildState::append_include_recursive(const std::filesystem::path& path) {
    for (auto entry : std::filesystem::directory_iterator(path)) {
        if(entry.is_directory())
            append_include_recursive(entry.path());
    }

    include_dirs.push_back(path);
}

void BuildState::append_src(const std::filesystem::path& path, bool recursive) {
    for (auto entry : std::filesystem::directory_iterator(path)) {
        if(entry.is_directory() && recursive)
            append_include_recursive(entry.path());

        if (entry.is_regular_file() && (entry.path().extension() == ".c" ||
                                        entry.path().extension() == ".cpp")) {
          remaining_source_files.push_back(entry.path());
        }
    }
}
