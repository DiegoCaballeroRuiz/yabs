#pragma once

#include <cstdint>
#include <string>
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

    struct ContentDir {
        struct ContentDirOptions {
            bool recursive = true;
        };

        std::string path;
        ContentDirOptions options;
    };

    // Struct contents

    LanguageVersion language_version;

    std::vector<ContentDir> src_dirs;
    std::vector<ContentDir> include_dirs;
    std::vector<ContentDir> lib_dirs;

    OutputType output_type;
    std::string output_name;
    std::string output_dir;
};

} // namespace yabs  
