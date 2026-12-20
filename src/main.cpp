#include <array>
#include <iostream>

#include "Args.h"
#include "ArgHandler.h"

const std::array<std::string, 4> VALID_CMDS = {"init", "new", "build", "help"};

int main(int argc, char **argv) {
    yabs::Args args(argc, argv);
    yabs::ArgHandler handler("yabs");

    std::string subcommand;
    handler.register_positional("SUBCOMMAND", &subcommand, "subcommand to run");

    bool ok = handler.handle(args);
    if(!ok) {
        handler.print_usage();
        return 1;
    }

    for(std::string cmd : VALID_CMDS) {
        if(subcommand == cmd) {
            std::cout << "Valid command";
            return 0;
        }
    }

    std::cerr << "Unkown command `" << subcommand << "`\n";
    std::cout << "Available subcommands will be printed soon!\n";
    return 1;
}
