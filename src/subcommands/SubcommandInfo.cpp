#include "SubcommandInfo.h"
#include "Utils.h"

#include <iostream>

void
yabs::print_subcommands() {
    std::cout << "Available subcommands:\n";
    for(auto command : SUBCOMMANDS)
        print_param(command.name, command.description);
}
