#include "Compiler.h"

#include <filesystem>

#include "Filesystem.h"

using namespace yabs;

bool compiler::windows_style(const std::string &compiler) {
    const std::string executable_name = std::filesystem::path(compiler).stem().string();
    return executable_name == "cl" | executable_name == "clang-cl";
}

bool compiler::works(const std::string& compiler) {
    const std::string version_cmd = compiler::windows_style(compiler) ? "/?" : "--version";
    return run_cmd(compiler + " " + version_cmd);
}

std::optional<std::string> compiler::find_compiler(bool cpp) {
    if(cpp) {
        for(std::string option : CPPC_CANDIDATES)
            if(compiler::works(option)) return option;
    } else {
        for(std::string option : CC_CANDIDATES)
            if(compiler::works(option)) return option;
    }

    return std::nullopt;
}
