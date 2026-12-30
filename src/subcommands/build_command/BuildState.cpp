 #include "BuildState.h"
#include "Utils.h"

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

    std::string file = remaining_source_files[remaining_source_files.size() - 1];
    remaining_source_files.pop_back();
    return file;
}

std::filesystem::path BuildState::include(bool windows_style) const {
    std::stringstream ss;
    std::string include_flag = windows_style ? "/I" : "-I";

    for(std::string file : include_dirs) 
        ss << include_flag << file << " ";

    return std::filesystem::path(ss.str());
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
