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
#include "BuildState.h"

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
    parser.register_flag("-j",        &jobs,       "TODO: number of parallel jobs to compile with");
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
    // Get the compiler
    bool is_cpp = config.language_version >= BuildConfig::LanguageVersion::CPP_11;

    const auto compiler = config.preferred_compiler != ""
        ? config.preferred_compiler
        : compiler::find_compiler(is_cpp);

    if(!compiler) {
        print_error("No C/C++ compiler found for this machine");
        return false;
    }

    print_info("detected `", *compiler, "` compiler available");
    bool on_windows = compiler::windows_style(*compiler);
    if(on_windows) print_info("`", *compiler, "` is a msvc style compiler");

    // Create the `.yabs` temp directory
    if(!std::filesystem::exists(".yabs")) {
        if(!std::filesystem::create_directory(".yabs")) {
            print_error("Failed to create directory `.yabs`");
            return false;
        }

        std::string gitignore_path = os_path({".yabs", ".gitignore"});
        auto gitignore = create_file(gitignore_path);
        if(!gitignore) {
            print_error("Failed to create file `", gitignore_path, "`");
            return false;
        }

        *gitignore << "# This file was autogenerated by yabs, please do not modify\n";
        *gitignore << "*\n";
    }

    BuildState state(config);

    // Output the assembled files
    std::string include_string   = state.include(on_windows);
    std::string assembler_flag   = on_windows ? "/c"   : "-c";
    std::string output_flag      = on_windows ? "/Fo"  : "-o ";
    std::string output_extension = on_windows ? ".obj" : ".o";

    while(auto file = state.pop_source_file()) {
        std::string compile_command = 
            *compiler 
            + " " 
            + include_string 
            + " " 
            + assembler_flag
            + " "
            + file->string()
            + " "
            + output_flag
            + os_path({".yabs", file->stem().string()})
            + output_extension;

        if(!run_cmd(compile_command)) {
            print_error("Compilation failed while assembling file `", file->filename().string(), "`");
            return false;
        };
    }

    // Compile the final program
    if(!std::filesystem::exists(config.output_dir)) {
        std::filesystem::create_directories(config.output_dir);
        print_info("Created directory `", config.output_dir, "`");
    }

    std::string compile_command;
    if(on_windows) {
        switch(config.output_type) {
            case BuildConfig::OutputType::Executable:
                compile_command = *compiler + " .yabs\\*.o /Fe " + os_path({config.output_dir, config.output_name}) + ".exe";
                break;
            case BuildConfig::OutputType::StaticLibrary:
                // lib /OUT:foo.lib foo.obj
                compile_command = "lib /OUT:" + os_path({config.output_dir, config.output_name}) + ".lib .yabs\\*.o";
                break;
            case BuildConfig::OutputType::DynamicLibrary:
                // cl /LD foo.c /Febin\mylib.dll
                compile_command = *compiler + " /LD .yabs\\*.o /Fe " + os_path({config.output_dir, config.output_name}) + ".dll";
                break;
        }
    } else {
        switch(config.output_type) {
            case BuildConfig::OutputType::Executable:
                compile_command = *compiler + " .yabs/*.o -o " + os_path({config.output_dir, config.output_name});
                break;
            case BuildConfig::OutputType::StaticLibrary:
                compile_command = "ar rcs " + os_path({config.output_dir, config.output_name}) + ".a .yabs/*.o";
                break;
            case BuildConfig::OutputType::DynamicLibrary:
                compile_command = *compiler + " -shared -fPIC .yabs/*.o -o " + os_path({config.output_dir, config.output_name}) + ".so";
                break;
        }
    }

    if(!run_cmd(compile_command)) {
        print_error("Failed to compile final binary output");
        return false;
    }

    print_info("Program compiled succesfully");
    return true;
}

bool Build::execute() {
    if(help) {
        print_usage();
        return true;
    }

    if(!read_config()) 
        return false;

    if(verbose)
        display_config(config);

    return build_program();
}

