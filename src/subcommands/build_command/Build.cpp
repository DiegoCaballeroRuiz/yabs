#include "Build.h"

#include "ArgParser.h"
#include "BuildConfig.h"
#include "Utils.h"

using namespace yabs;

Build::Build(const std::string &name)
    : Subcommand(name), help(false), release(false), no_lsp(false), jobs(1),
      config()
{}

bool Build::init(Args& args) {
    parser.register_flag("--help",    &help,    "print this message");
    parser.register_flag("--release", &release, "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("-j",        &jobs,    "Number of parallel jobs to compile with");
    parser.register_flag("--no-lsp",  &no_lsp,  "Don't generate a `compile_commands.json` file");

    return Subcommand::init(args);
}

bool Build::execute() {
    print_error("Subcommand build not yet implemented");
    return false;
}
