#include "Subcommands.h"

#include <iostream>

#include "ArgParser.h"

using namespace yabs;

bool yabs::subcommand_new(yabs::Args &args) {
    ArgParser parser("yabs new");

    // Positional arguments
    std::string dirname;
    parser.register_positional("NAME", &dirname, "Name of the directory to create and initialize");

    // Optional arguments
    bool help = false;
    parser.register_flag("--help", &help, "print this message");

    bool no_repo = false;
    parser.register_flag("--no-repo", &no_repo, "do not initialize a git repository or create a .gitignore file");

    bool no_example = false;
    parser.register_flag("--no-example", &no_example, "do not create an example `build.lua` file");

    if(!parser.parse(args)) {
        parser.print_usage();
        return false;
    }

    std::cerr << "TODO: subcommand new not implemented\n";
    return false;
}
