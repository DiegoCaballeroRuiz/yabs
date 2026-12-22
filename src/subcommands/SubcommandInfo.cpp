#include "SubcommandInfo.h"

#include <iostream>

void
yabs::print_subcommands() {
    std::cout << "Available subcommands:\n";
    for(auto command : SUBCOMMANDS)
        std::cout << "    " << command.name << ": " << command.description << "\n";
}
