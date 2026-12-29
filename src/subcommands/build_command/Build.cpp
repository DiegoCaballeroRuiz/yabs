#include "Build.h"

#include <filesystem>
#include <iostream>
#include <lua.hpp>

#include "ArgParser.h"
#include "BuildConfig.h"
#include "LuaHandle.h"
#include "Utils.h"
#include "Filesystem.h"
#include "BuildAPI.h"
#include "Compiler.h"

using namespace yabs;


Build::Build(const std::string &name)
    : Subcommand(name), help(false), release(false), no_lsp(false), display(false),
    jobs(1), build_file(DEFAULT_FILE), config(), task_configs()
{}

bool Build::init(Args& args) {
    parser.register_flag("--help",    &help,       "print this message");
    parser.register_flag("--release", &release,    "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("--no-lsp",  &no_lsp,     "Don't generate a `compile_commands.json` file");
    parser.register_flag("--display", &display,    "display information about the build before building");
    parser.register_flag("-j",        &jobs,       "Number of parallel jobs to compile with");
    parser.register_flag("--file",    &build_file, "the name of the build script file (build.lua by default)");

    return Subcommand::init(args);
}

void display_config(const BuildConfig& config) {
    std::cout << "--------------------\n";
    std::cout << "BUILD CONFIGURATION:\n";
    std::cout << "--------------------\n";

    // Version
    std::string version;
    switch(config.language_version) {
        case BuildConfig::LanguageVersion::NotSpecified: version = "NotSpecified"; break;
        case BuildConfig::LanguageVersion::ANSI_C:       version = "ANSI_C";       break;
        case BuildConfig::LanguageVersion::C99:          version = "C99";          break;
        case BuildConfig::LanguageVersion::C11:          version = "C11";          break;
        case BuildConfig::LanguageVersion::C17:          version = "C17";          break;
        case BuildConfig::LanguageVersion::C23:          version = "C23";          break;
        case BuildConfig::LanguageVersion::CPP_11:       version = "CPP_11";       break;
        case BuildConfig::LanguageVersion::CPP_14:       version = "CPP_14";       break;
        case BuildConfig::LanguageVersion::CPP_17:       version = "CPP_17";       break;
        case BuildConfig::LanguageVersion::CPP_20:       version = "CPP_20";       break;
        case BuildConfig::LanguageVersion::CPP_23:       version = "CPP_23";       break;
    }
    std::cout << "language version: " << version << "\n\n";

    // Src dirs
    std::cout << "src dirs:";
    for(auto dir : config.src_dirs) {
        std::cout << "\n    " << dir.path;
        if(dir.options.recursive) std::cout << " (recursive)";
    }
    std::cout << "\n\n";

    // include dirs
    std::cout << "include dirs:";
    for(auto dir : config.include_dirs) {
        std::cout << "\n    " << dir.path;
        if(dir.options.recursive) std::cout << " (recursive)";
    }
    std::cout << "\n\n";

    // lib dirs
    if(!config.lib_dirs.empty()) std::cout << "lib dirs:";
    for(auto dir : config.lib_dirs) { 
        std::cout << "\n    " << dir.path;
        if(dir.options.recursive) std::cout << " (recursive)"; 
    }
    if(!config.lib_dirs.empty()) std::cout << "\n\n";

    // Output
    std::string type;
    switch(config.output_type) {
        case BuildConfig::OutputType::Executable:     type = "Executable";     break;
        case BuildConfig::OutputType::StaticLibrary:  type = "StaticLibrary";  break;
        case BuildConfig::OutputType::DynamicLibrary: type = "DynamicLibrary"; break;
    }

    std::cout << "Output type: " << type << "\n\n";
    std::cout << "Output name: " << config.output_name << "\n\n";
    std::cout << "Output dir: "  << config.output_dir  << "\n";
    std::cout << "--------------------\n\n";
}


bool Build::read_config() {
    if(!std::filesystem::exists(build_file)) {

        if(build_file != build_file) {
            print_error("build file with name `", build_file, "` not found");
            return false;
        } else {
            std::cout << "no `build.lua` file found. Using default configuration...\n";
            set_defaults();
            return true;
        }
    }

    LuaHandle lua;
    lua_State* L = lua.state();

    lapi::create_yabs_table(&config, release, L);

    if(luaL_dofile(L, build_file.c_str()) != LUA_OK) {
        print_error("Failed to run build script: ", lua_tostring(L, -1));
        lua_pop(L, 1);
        return false;
    }

    set_defaults();
    return true;
}

void Build::set_defaults() {
    // No src directories specified
    if(config.src_dirs.empty()) {
        config.src_dirs.push_back(
            BuildConfig::AppendDir {
                "src",
                BuildConfig::AppendDir::Opts {true}
            }
        );
    }

    // No include directories specified
    if(config.include_dirs.empty()) {
        config.include_dirs.push_back(
            BuildConfig::AppendDir {
                "src",
                BuildConfig::AppendDir::Opts {true}
            }
        );
    }

    // No output dir specified
    if(config.output_dir.empty()) {
        config.output_dir = os_path({"target", release ? "release" : "debug"});
    }

    // No output name specified
    if(config.output_name.empty()) {
        config.output_name = "default"; // TODO: change to something meaningfull once jobs are included in the mix
    }

}

bool Build::build_program() {
    bool is_cpp = config.language_version >= BuildConfig::LanguageVersion::CPP_11;
    const auto compiler = compiler::find_compiler(is_cpp);
    if(!compiler) {
        print_error("No C/C++ compiler found for this machine");
        return false;
    }

    print_info("detected `", *compiler, "` compiler available");

    print_todo("build_program not yet implemented");
    return false;
}

bool Build::execute() {
    if(!read_config()) 
        return false;

    if(display)
        display_config(config);

    return build_program();
}

