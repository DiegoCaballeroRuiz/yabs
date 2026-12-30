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

    for(auto dir : config.lib_dirs) 
        append_libs(dir.path, dir.options.recursive);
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

std::string BuildState::libs() const {
    std::stringstream ss;

    for(const std::filesystem::path& file : lib_files) 
        ss << file.string() << " ";

    return ss.str();
}

void BuildState::append_include_recursive(const std::filesystem::path& path) {
    if(!std::filesystem::exists(path)) 
        print_error("Directory `", path.string(), "` does not exist (referenced as inlcude directory)");

    for (auto entry : std::filesystem::directory_iterator(path)) {
        if(entry.is_directory())
            append_include_recursive(entry.path());
    }

    include_dirs.push_back(path);
}

void BuildState::append_src(const std::filesystem::path& path, bool recursive) {
    if(!std::filesystem::exists(path)) 
        print_error("Directory `", path.string(), "` does not exist (referenced as source code directory)");

    for (auto entry : std::filesystem::directory_iterator(path)) {

        if(entry.is_directory() && recursive) {
            append_src(entry.path(), recursive);
        }

        else if (entry.is_regular_file() && (entry.path().extension() == ".c" ||
                                        entry.path().extension() == ".cpp")) {
          remaining_source_files.push_back(entry.path());
        }
    }
}


void BuildState::append_libs(const std::filesystem::path& path, bool recursive) {
    if(!std::filesystem::exists(path)) 
        print_error("Directory `", path.string(), "` does not exist (referenced as library code directory)");

    for (auto entry : std::filesystem::directory_iterator(path)) {
        if(entry.is_directory() && recursive)
            append_libs(entry.path(), recursive);

        else if (entry.is_regular_file() && (entry.path().extension() == ".a" ||
                                        entry.path().extension() == ".lib")) {
          lib_files.push_back(entry.path());
        }
    }
}

