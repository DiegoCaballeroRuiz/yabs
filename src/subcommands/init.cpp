#include "ArgParser.h"

#include <iostream>

#include "Subcommands.h"

using namespace yabs;

bool yabs::subcommand_init(Args &args) {
    ArgParser parser("yabs init");

    // Positional arguments
    std::string dirname;
    parser.register_positional("DIR", &dirname, "The directory to initialize");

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

    std::cerr << "TODO: subcommand init not implemented\n";
    return false;
}
