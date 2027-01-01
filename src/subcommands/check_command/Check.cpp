#include "Check.h"

#include "BuildConfig.h"
#include "Utils.h"
#include "LuaHandle.h"
#include "Filesystem.h"
#include "BuildAPI.h"

using namespace yabs;

Check::Check(const std::string name) 
    : Subcommand(name), help(false), release(false), verbose(false),
    cpp(false), build_file(DEFAULT_BUILDSCRIPT), task_configuration()
{
    // Always create the default task configuration
    task_configuration.emplace("default", BuildConfig("default"));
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
    print_info("Preferred compiler: ", config.preferred_compiler.empty()
            ? "Not specified"
            : config.preferred_compiler);
    print_info("");


    // Src dirs
    print_info("Source code directories:");
    for(auto dir : config.src_dirs) {
        print_info("    ", dir.path.string());
        if(dir.options.recursive) print_info("    ^ recursively");
    }
    print_info("");

    // include dirs
    print_info("Inclusion directories:");
    for(auto dir : config.include_dirs) {
        print_info("    ", dir.path.string());
        if(dir.options.recursive) print_info("    ^ recursively");
    }
    print_info("");

    // lib dirs
    if(!config.lib_dirs.empty()) print_info("Library directories:");
    for(auto dir : config.lib_dirs) { 
        print_info("    ", dir.path.string());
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

    print_info("Output dir: " , config.output_dir.string());
    print_info("--------------------"); 
    print_info("");
}

void Check::set_defaults() {
    for(auto [name, config]: task_configuration) {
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
            config.output_name = name; // TODO: change to something meaningfull once jobs are included in the mix
        }
    }
}

bool Check::init(Args& args) {
    parser.register_flag("--help",    &help,       "print this message");
    parser.register_flag("--release", &release,    "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("--verbose", &verbose,    "display information about the build configuration after checking");
    parser.register_flag("--cpp",     &cpp,        "if no language version is specified, use C++11 instead of C99");
    parser.register_flag("--file",    &build_file, "the name of the build script file (`build.lua` by default)");

    return Subcommand::init(args);
}

bool Check::execute() {
    if(help) {
        print_usage();
        return true;
    }

    if(!std::filesystem::exists(build_file)) {

        if(build_file != DEFAULT_BUILDSCRIPT) {
            print_error("build file with name `", build_file, "` not found");
            return false;
        } else {
            print_info("no `build.lua` file found. Using default configuration...");
            set_defaults();
            if(verbose) display_config(task_configuration.at("default"));
            return true;
        }
    }

    LuaHandle lua;
    lua_State* L = lua.state();

    lapi::create_yabs_table(&task_configuration, release, L);

    if(luaL_dofile(L, build_file.c_str()) != LUA_OK) {
        print_error("Failed to run build script: ", lua_tostring(L, -1));
        lua_pop(L, 1);
        return false;
    }

    set_defaults();
    if(verbose) display_config(task_configuration.at("default"));

    return true;
}
