#pragma once

#include <optional>
#include <string>
#include <vector>
#include <filesystem>

#include "BuildConfig.h"

namespace yabs {

class BuildUnit {
    // Compilation information
    std::vector<std::filesystem::path> remaining_source_files;
    std::vector<std::filesystem::path> include_dirs;
    std::vector<std::filesystem::path> lib_files;

    void append_src(const std::filesystem::path& path, bool recursive);
    void append_libs(const std::filesystem::path& path, bool recursive);
    void append_include_recursive(const std::filesystem::path& path);
public:
    BuildUnit(const BuildConfig& config);
    ~BuildUnit() = default;


    // During compilation information and state
    std::optional<std::filesystem::path> pop_source_file();
    std::string include_flags(bool windows_style) const;
    std::string lib_flags() const;
};

} // namespace yabs

