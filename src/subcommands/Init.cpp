#include "Init.h"

#include <filesystem>
#include <fstream>

#include "Utils.h"
#include "Filesystem.h"
#include "embedded/embedded.h"

using namespace yabs;

Init::Init(const std::string& name) 
    : Subcommand(name), help(false), no_example(false), no_repo(false), branch_name("main"), cxx_std("C11")
{}

bool Init::init(Args& args) {
    parser.register_positional("DIR", &dir_name, "The directory to initialize");

    parser.register_flag("--help",       &help,        "print this message");
    parser.register_flag("--no-repo",    &no_repo,     "do not initialize a git repository");
    parser.register_flag("--branch",     &branch_name, "name of the default git branch (defaults to \"main\")");
    parser.register_flag("--no-example", &no_example,  "do not create an example `build.lua` and `src` directory");
    parser.register_flag("--std",        &cxx_std,     "C/C++ standard of the project to initialize");

    return Subcommand::init(args);
}

bool Init::execute() {
    if(help || dir_name == "--help") {
        print_usage();
        return true;
    }

    if(!std::filesystem::exists(dir_name) || !std::filesystem::is_directory(dir_name)) {
        print_error("File `", dir_name, "` does not exist or is not a directory");
        return false;
    }

    if(!no_repo) {
        if(!run_cmd("git init", dir_name)) {
            print_error("Failed to initialize git repo in directory `", dir_name, "`");
            return false;
        }

        if(!run_cmd("git branch -M " + branch_name, dir_name)) {
            print_error("Failed to rename branch to `", branch_name, "` in the git repo located at `", dir_name, "`");
            return false;
        }
    }

    if (!no_example) {
        // TODO: Add example that actually depends on cxx_std

        if (!std::filesystem::create_directory(os_path({dir_name, "src"}))) {
            print_error("Failed to create the `src` directory");
            return false;
        };

        std::ofstream src(os_path({dir_name, "src", "main.c"}));
        src << embed::embed_main_c;
        src.close();

        std::ofstream build(os_path({dir_name, "build.lua"}));
        build << embed::embed_build_lua;
        build.close();
    }

    return true;
}
