#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

namespace yabs {

class BuildConfig {
    // Dependency management
    struct DependencyNode {
        const BuildConfig* config;
        std::vector<std::size_t> dependencies;
    };
    inline static std::vector<DependencyNode> dependency_graph;

    // Metadata
    std::size_t id;
    std::string name;
public:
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

    // Public contents
    LanguageVersion language_version;

    std::vector<AppendDir> src_dirs;
    std::vector<AppendDir> include_dirs;
    std::vector<AppendDir> lib_dirs;

    OutputType output_type;
    std::string output_name;
    std::filesystem::path output_dir;

    std::string preferred_compiler;

    // Constructors
    BuildConfig(const std::string& name);
    BuildConfig(const BuildConfig&) = delete;
    BuildConfig& operator=(const BuildConfig&) = delete;

    // Dependency management
    const std::string& get_name() const;
    std::size_t get_id() const;
    void add_dependency(std::size_t dependency_id);

    using DependencyGraph = std::vector<DependencyNode>;
    inline static const DependencyGraph& graph() { 
        return dependency_graph; 
    }
};

// Used to track tasks via name identifier
using TaskCollection = std::unordered_map<std::string, BuildConfig>;

} // namespace yabs  
