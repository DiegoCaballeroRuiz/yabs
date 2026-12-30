#pragma once

#include <optional>
#include <string>
#include <vector>
#include <filesystem>

#include "BuildConfig.h"

namespace yabs {

class BuildState {
    std::vector<std::filesystem::path> remaining_source_files;
    std::vector<std::filesystem::path> include_dirs;
    std::vector<std::filesystem::path> lib_files;

    void append_src(const std::filesystem::path& path, bool recursive);
    void append_libs(const std::filesystem::path& path, bool recursive);
    void append_include_recursive(const std::filesystem::path& path);
public:
    BuildState(const BuildConfig& config);
    ~BuildState() = default;

    std::optional<std::filesystem::path> pop_source_file();
    std::string include(bool windows_style) const;
    std::string libs() const;
};

} // namespace yabs

