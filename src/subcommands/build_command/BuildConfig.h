#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace yabs {

struct BuildConfig {
    // Type definitions

    enum class LanguageVersion : uint8_t {
        NotSpecified,

        // C
        ANSI_C,
        C99,
        C11,
        C17,
        C23,

        // C++
        CPP_11,
        CPP_14,
        CPP_17,
        CPP_20,
        CPP_23,
    };

    enum class OutputType : uint8_t {
        Executable,
        StaticLibrary,
        DynamicLibrary
    };

    struct AppendDir {
        struct Opts {
            bool recursive = true;
        };

        std::filesystem::path path;
        Opts options;
    };

    // Struct contents

    LanguageVersion language_version;

    std::vector<AppendDir> src_dirs;
    std::vector<AppendDir> include_dirs;
    std::vector<AppendDir> lib_dirs;

    OutputType output_type;
    std::string output_name;
    std::filesystem::path output_dir;

    std::string preferred_compiler;
};

} // namespace yabs  
