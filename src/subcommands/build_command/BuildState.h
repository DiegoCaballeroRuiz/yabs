#pragma once

#include <optional>
#include <vector>
#include <filesystem>

#include "BuildConfig.h"

namespace yabs {

class BuildState {
    std::vector<std::filesystem::path> remaining_source_files;
    std::vector<std::filesystem::path> include_dirs;

    void append_src(const std::filesystem::path& path, bool recursive);
    void append_include_recursive(const std::filesystem::path& path);
public:
    BuildState(const BuildConfig& config);
    ~BuildState() = default;

    std::optional<std::filesystem::path> pop_source_file();
    std::filesystem::path include(bool windows_style) const;
};

} // namespace yabs

