#include "Build.h"

#include <filesystem>
#include <lua.hpp>
#include <optional>
#include <vector>

#include "ArgParser.h"
#include "BuildConfig.h"
#include "Check.h"
#include "Utils.h"
#include "Filesystem.h"
#include "Compiler.h"
#include "BuildUnit.h"


using namespace yabs;

Build::Build(const std::string &name)
    : Check(name), no_lsp(false), jobs(1), build_dir(DEFAULT_BUILDDIR)
{}

bool Build::init(Args& args) {
    parser.register_flag("--no-lsp", &no_lsp, "TODO: don't generate a `compile_commands.json` file");
    parser.register_flag("-j",       &jobs,   "TODO: number of parallel jobs to compile with");
    parser.register_flag("--build-dir", &build_dir, "directory where the build files are written (`build` by default)");

    return Check::init(args);
}

bool Build::compile_task(const BuildConfig& config) {
    // Get the compiler
    bool is_cpp = config.language_version >= BuildConfig::LanguageVersion::CPP_11;

    const auto compiler = !config.preferred_compiler.empty()
        ? config.preferred_compiler
        : compiler::find_compiler(is_cpp);

    if(!compiler) {
        print_error("No C/C++ compiler found for this machine");
        return false;
    }

    if(!config.preferred_compiler.empty() && !compiler::works(*compiler)) {
        print_error("Specified compiler is not available or does not work");
        return false;
    }

    print_info("detected `", *compiler, "` compiler available");


    // Create the build file directory
    if(!std::filesystem::exists(build_dir)) {
        if(!std::filesystem::create_directory(build_dir)) {
            print_error("Failed to create directory `", build_dir, "`");
            return false;
        }

        std::filesystem::path gitignore_path = os_path({build_dir, ".gitignore"});
        auto gitignore = create_file(gitignore_path);
        if(!gitignore) {
            print_error("Failed to create file `", gitignore_path.string(), "`");
            return false;
        }

        *gitignore << GITIGNORE_MSG << "*\n";
    }

    // Create the task subdirectory
    std::filesystem::path intermediate_dir = os_path({build_dir, config.get_name()});
    if(!std::filesystem::exists(intermediate_dir)) {
        if(!std::filesystem::create_directory(intermediate_dir)) {
            print_error("Failed to create directory `", intermediate_dir, "`");
            return false;
        }
    }

    bool on_windows = compiler::windows_style(*compiler);

    // Output the assembled files
    BuildUnit unit(config);
    std::string include_string    = unit.include_flags(on_windows);
    std::string assembler_flag    = on_windows  ? "/c"   : "-c";
    std::string output_flag       = on_windows  ? "/Fo"  : "-o ";
    std::string output_extension  = on_windows  ? ".obj" : ".o";
    std::string debug_flag        = on_windows  ? "/Z7"  : "-g";
    std::string optimization_none = on_windows  ? "/0d"  : "-O0";
    std::string optimization_max  = on_windows  ? "/02 /MD /NDEBUG" : "-O2 -DNDEBUG";

    std::string opt_and_debug = release 
                ? optimization_max
                : (debug_flag + " " + optimization_none);

    while(auto file = unit.pop_source_file()) {
        std::string compile_command = 
            *compiler
            + " "
            + opt_and_debug
            + " " 
            + include_string 
            + " " 
            + assembler_flag
            + " "
            + file->string()
            + " "
            + output_flag
            + os_path({intermediate_dir, file->stem().string()}).string()
            + output_extension;

        if(!run_cmd(compile_command, std::filesystem::current_path(), ONLY_STDERR)) {
            print_error("Compilation failed while assembling file `", file->filename().string(), "`");
            return false;
        };
    }

    // Compile the final program
    if(!std::filesystem::exists(config.output_dir)) {
        if(!std::filesystem::create_directories(config.output_dir)) {
            print_error("Failed to create directory for build output");
            return false;
        };
        print_info("Created directory `", config.output_dir.string(), "`");

        const std::filesystem::path gitignore_path = config.output_dir/".gitignore";
        auto gitignore = create_file(gitignore_path);
        if(!gitignore) {
            print_error("Failed to create `.gitignore` for build output");
            return false;
        }

        *gitignore << GITIGNORE_MSG << "*\n";
        print_info("Created file `", gitignore_path.string(), "`");
    }

    std::string libs_to_link = unit.lib_flags();
    std::filesystem::path output_path = os_path({config.output_dir, config.output_name});
    std::string compile_command;
    if(on_windows) {
        switch(config.output_type) {
            case BuildConfig::OutputType::Executable:
              compile_command =
                  *compiler + " " + opt_and_debug + " " +
                  intermediate_dir.string() + "\\*.o " +
                  libs_to_link + " /Fe " + output_path.string() + ".exe";
              break;
            case BuildConfig::OutputType::StaticLibrary:
              compile_command =
                  "lib /OUT:" + output_path.string() + ".lib " +
                  intermediate_dir.string() + "\\*.o " +
                  libs_to_link;
              break;
            case BuildConfig::OutputType::DynamicLibrary:
              compile_command =
                  *compiler + " " + opt_and_debug + " /LD " +
                  intermediate_dir.string() + "\\*.o " +
                  libs_to_link + " /Fe " + output_path.string() + ".dll";
              break;
        }
    } else {
        switch(config.output_type) {
            case BuildConfig::OutputType::Executable:
              compile_command =
                  *compiler + " " + opt_and_debug + " " +
                  intermediate_dir.string() + "/*.o " +
                  libs_to_link + "-o " + output_path.string();
              break;
            case BuildConfig::OutputType::StaticLibrary:
                if(!libs_to_link.empty()) {
                    print_error("linking static libraries to a static library output is not supported");
                    return false;
                }
                compile_command =
                    "ar rcs " + output_path.string() + ".a " +
                    intermediate_dir.string() + "/*.o";
                break;
            case BuildConfig::OutputType::DynamicLibrary:
              compile_command =
                  *compiler + " " + opt_and_debug + " -shared -fPIC " +
                  intermediate_dir.string() + "/*.o " +
                  libs_to_link + " -o " + output_path.string() + ".so";
              break;
        }
    }

    if(!run_cmd(compile_command, std::filesystem::current_path(), ONLY_STDERR)) {
        print_error("Failed to compile final binary output");
        return false;
    }

    print_info("Program compiled succesfully");
    return true;
    print_todo("build_unit not implemented");
    return false;
}

bool Build::dfs_build(std::size_t index, std::vector<bool>& visited) {
    if(visited[index]) return true;

    const BuildConfig::DependencyGraph& graph = BuildConfig::graph();
    for(auto dependency : graph[index].dependencies) {
        if(!dfs_build(dependency, visited)) {
            return false;
        }
    }

    visited[index] = true;
    std::string task_name = graph[index].config->get_name();
    return compile_task(task_configuration.at(graph[index].config->get_name()));
}

bool Build::execute() {
    if(help) {
        print_usage();
        return true;
    }

    if(!Check::execute()) {
        return false;
    }

    std::vector<bool> visited(BuildConfig::graph().size());
    for(std::size_t i = 0; i < visited.size(); ++i) {
        if(!dfs_build(i, visited)) {
            return false;
        };
    }

    return true;
}
