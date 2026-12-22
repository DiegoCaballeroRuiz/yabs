#include <iostream>

#include "Args.h"
#include "ArgParser.h"
#include "Subcommand.h"
#include "SubcommandInfo.h"

int main(int argc, char **argv) {
    yabs::Args args(argc, argv);
    args.next(); // Discard program name

    yabs::ArgParser parser("yabs");

    std::string subcommand;
    parser.register_positional("SUBCOMMAND", &subcommand, "subcommand to run");

    if(!parser.parse(args)) {
        parser.print_usage();
        yabs::print_subcommands();
        return 1;
    }

    for(yabs::SubcommandInfo info : yabs::SUBCOMMANDS) {
        if(subcommand == info.name) {
            auto command = info.constructor();

            if(!command->init(args)) {
                std::cerr << "Failed to parse subcommand `" + subcommand + "`:\n";
                command->print_errors();
                command->print_usage();
                return 1;
            }

            if(command->execute())
                return 0;

            std::cerr << "Something went wrong during subcommand `" << subcommand << "`\n";
            return 1;
        }
    }

    std::cerr << "Unknown subcommand `" << subcommand << "`\n";
    yabs::print_subcommands();
    return 1;
}
