#include "Init.h"

#include "Filesystem.h"
#include "Utils.h"
#include "embedded.h"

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
        std::filesystem::path src_path = os_path({dir_name, "src"});
        if (!std::filesystem::create_directory(src_path)) {
            print_error("Failed to create the `src` directory");
            return false;
        };
        print_info("Created directory `", src_path.string(), "`");

        if (cpp) {
            // Create source file
            std::filesystem::path main_path = os_path({dir_name, "src", "main.cpp"});
            if(!create_file_with_content(main_path, embed::main_cpp, embed::main_cpp_len)) {
                print_error("Could not create or write to file `", main_path.string(), "`");
            }

            // Create build file
            std::filesystem::path build_path = os_path({dir_name, "build.lua"});
            if(!create_file_with_content(build_path, embed::build_cpp, embed::build_cpp_len)) {
                print_error("Could not create or write to file `", build_path.string(), "`");
            }

        } else {
            // Create source file
            std::filesystem::path main_path = os_path({dir_name, "src", "main.c"});
            if(!create_file_with_content(main_path, embed::main_c, embed::main_c_len)) {
                print_error("Could not create or write to file `", main_path.string(), "`");
            }

            // Create build file
            std::filesystem::path build_path = os_path({dir_name, "build.lua"});
            if(!create_file_with_content(build_path, embed::build_c, embed::build_c_len)) {
                print_error("Could not create or write to file `", build_path.string(), "`");
            }
        }
    }

    // Create .clangd lsp-info file
    if(!no_lsp) {
        std::filesystem::path clangd_path = os_path({dir_name, ".clangd"});
        if(!create_file_with_content(clangd_path, embed::dot_clangd, embed::dot_clangd_len)) {
            print_error("Could not create or write to file `", clangd_path.string(), "`");
        }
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
            std::filesystem::path gitignore_path = os_path({dir_name, ".gitignore"});
            auto gitignore = create_file(gitignore_path);
            if(!gitignore) {
                print_error("Failed to create file `", gitignore_path.string(), "`");
                return false;
            }
            *gitignore << ".clangd\n";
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
