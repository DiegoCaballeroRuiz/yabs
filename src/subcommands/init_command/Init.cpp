#include "Init.h"

#include <filesystem>
#include <fstream>

#include "Filesystem.h"
#include "Utils.h"
#include "embedded/embedded.h"

using namespace yabs;

Init::Init(const std::string &name)
    : Subcommand(name), help(false), no_example(false), no_repo(false),
      commit(false), no_lsp(false), cpp(false), branch_name("main")
{}

    bool Init::init(Args &args) {
        parser.register_positional("DIR", &dir_name, "The directory to initialize");

        parser.register_flag("--help",        &help,        "print this message");
        parser.register_flag("--no-repo",     &no_repo,     "do not initialize a git repository");
        parser.register_flag("--commit",      &commit,      "make an initial commit for git");
        parser.register_flag("--branch",      &branch_name, "name of the default git branch (defaults to `main`)");
        parser.register_flag( "--no-example", &no_example,  "do not create an example `build.lua` and `src` directory");
        parser.register_flag( "--no-lsp",     &no_lsp,      "do not create a .clangd file");
        parser.register_flag("--cpp",         &cpp,         "initialize the project for C++ instead of C");

        return Subcommand::init(args);
    }

bool Init::execute() {
    if (help || dir_name == "--help") {
        print_usage();
        return true;
    }

    if (!std::filesystem::exists(dir_name) || !std::filesystem::is_directory(dir_name)) {
        print_error("File `", dir_name, "` does not exist or is not a directory");
        return false;
    }


    if (!no_example) {
        // Create src/ directory
        if (!std::filesystem::create_directory(os_path({dir_name, "src"}))) {
            print_error("Failed to create the `src` directory");
            return false;
        };

        if (cpp) {
            // Create source file
            std::ofstream src(os_path({dir_name, "src", "main.cpp"}));
            src << embed::main_cpp;
            src.close();

            // Create build file
            std::ofstream build(os_path({dir_name, "build.lua"}));
            build << embed::build_cpp;
            build.close();
        } else {
            // Create source file
            std::ofstream src(os_path({dir_name, "src", "main.c"}));
            src << embed::main_c;
            src.close();

            // Create build file
            std::ofstream build(os_path({dir_name, "build.lua"}));
            build << embed::build_c;
            build.close();
        }
    }

    // Create .clangd lsp-info file
    if(!no_lsp) {
        std::ofstream clangd(os_path({dir_name, ".clangd"}));
        clangd << embed::dot_clangd;
        clangd.close();
    }

    if (!no_repo) {
        // Initialize git repo
        if (!run_cmd("git init", dir_name)) {
            print_error("Failed to initialize git repo in directory `", dir_name, "`");
            return false;
        }

        // Set branch to main or specified
        if (!run_cmd("git branch -M " + branch_name, dir_name)) {
            print_error("Failed to rename branch to `", branch_name, "` in the git repo located at `", dir_name, "`");
            return false;
        }

        // Addd .clangd to .gitignore
        if(!no_lsp) {
            std::ofstream gitignore(os_path({dir_name, ".gitignore"}));
            gitignore << ".clangd\n";
            gitignore.close();
        }

        // Make initial commit
        if(commit) {
            if(!run_cmd("git add .", dir_name)) {
                print_error("Failed to stage files on new repo");
                return false;
            }

            if(!run_cmd("git commit -m \"Initial commit\"", dir_name)) {
                print_error("Failed to perform initial commit on new repo");
                return false;
            }
        }
    }

    return true;
}
