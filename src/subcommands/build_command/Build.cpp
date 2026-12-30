#include "Build.h"

#include <filesystem>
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
    : Subcommand(name), help(false), release(false), no_lsp(false), verbose(false),
    cpp(false), jobs(1), build_file(DEFAULT_FILE), config(), task_configs()
{}

bool Build::init(Args& args) {
    parser.register_flag("--help",    &help,       "print this message");
    parser.register_flag("--release", &release,    "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("--no-lsp",  &no_lsp,     "don't generate a `compile_commands.json` file");
    parser.register_flag("--verbose", &verbose,    "display extra information about the build and during the build process");
    parser.register_flag("--cpp",     &cpp,        "if no language version is specified, use C++11 instead of C99");
    parser.register_flag("-j",        &jobs,       "number of parallel jobs to compile with");
    parser.register_flag("--file",    &build_file, "the name of the build script file (build.lua by default)");

    return Subcommand::init(args);
}

void display_config(const BuildConfig& config) {
    print_info("-------------------");
    print_info("BUILD CONFIGURATION");
    print_info("-------------------");

    // Version
    std::string version;
    switch(config.language_version) {
        case BuildConfig::LanguageVersion::NotSpecified: version = "not specified"; break;
        case BuildConfig::LanguageVersion::ANSI_C:       version = "ANSI C";        break;
        case BuildConfig::LanguageVersion::C99:          version = "C99";           break;
        case BuildConfig::LanguageVersion::C11:          version = "C11";           break;
        case BuildConfig::LanguageVersion::C17:          version = "C17";           break;
        case BuildConfig::LanguageVersion::C23:          version = "C23";           break;
        case BuildConfig::LanguageVersion::CPP_11:       version = "C++ 11";        break;
        case BuildConfig::LanguageVersion::CPP_14:       version = "C++ 14";        break;
        case BuildConfig::LanguageVersion::CPP_17:       version = "C++ 17";        break;
        case BuildConfig::LanguageVersion::CPP_20:       version = "C++ 20";        break;
        case BuildConfig::LanguageVersion::CPP_23:       version = "C++ 23";        break;
    }
    print_info("Language version: ", version);
    print_info("");

    // Preferred compiler
    print_info("Preferred compiler: ", config.preferred_compiler != "" 
            ? config.preferred_compiler 
            : "Not specified");
    print_info("");


    // Src dirs
    print_info("Source code directories:");
    for(auto dir : config.src_dirs) {
        print_info("    ", dir.path);
        if(dir.options.recursive) print_info("    ^ recursively");
    }
    print_info("");

    // include dirs
    print_info("Inclusion directories:");
    for(auto dir : config.include_dirs) {
        print_info("    ", dir.path);
        if(dir.options.recursive) print_info("    ^ recursively");
    }
    print_info("");

    // lib dirs
    if(!config.lib_dirs.empty()) print_info("Library directories:");
    for(auto dir : config.lib_dirs) { 
        print_info("    ", dir.path);
        if(dir.options.recursive) print_info("    ^ recursively");
    }
    if(!config.lib_dirs.empty()) print_info("");

    // Output
    std::string type;
    switch(config.output_type) {
        case BuildConfig::OutputType::Executable:     type = "executable";      break;
        case BuildConfig::OutputType::StaticLibrary:  type = "static library";  break;
        case BuildConfig::OutputType::DynamicLibrary: type = "dynamic library"; break;
    }

    print_info("Output type: ", type);
    print_info("");

    print_info("Output name: ", config.output_name); 
    print_info("");

    print_info("Output dir: " , config.output_dir);
    print_info("--------------------"); 
    print_info("");
}


bool Build::read_config() {
    if(!std::filesystem::exists(build_file)) {

        if(build_file != build_file) {
            print_error("build file with name `", build_file, "` not found");
            return false;
        } else {
            print_info("no `build.lua` file found. Using default configuration...");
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
    // No language version specified
    if(config.language_version == BuildConfig::LanguageVersion::NotSpecified) {
        config.language_version = cpp 
            ? BuildConfig::LanguageVersion::CPP_11
            : BuildConfig::LanguageVersion::C99;
    }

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

    const auto compiler = config.preferred_compiler != ""
        ? config.preferred_compiler
        : compiler::find_compiler(is_cpp);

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

    if(verbose)
        display_config(config);

    return build_program();
}

