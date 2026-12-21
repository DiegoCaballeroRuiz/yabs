#include <iostream>

#include "Args.h"
#include "ArgParser.h"
#include "Subcommands.h"

int main(int argc, char **argv) {
    yabs::Args args(argc, argv);
    yabs::ArgParser parser("yabs");

    std::string subcommand;
    parser.register_positional("SUBCOMMAND", &subcommand, "subcommand to run");

    if(!parser.parse(args)) {
        parser.print_usage();
        yabs::print_subcommands();
        return 1;
    }

    for(yabs::Subcommand command : yabs::SUBCOMMANDS) {
        if(subcommand == command.name) {
            if(command.func(args))
                return 0;

            std::cerr << "Something went wrong during subcommand `" << subcommand << "`\n";
            return 1;
        }
    }

    std::cerr << "Unknown subcommand `" << subcommand << "`\n";
    yabs::print_subcommands();
    return 1;
}
