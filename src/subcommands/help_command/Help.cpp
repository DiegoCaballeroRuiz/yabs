#include "Help.h"

#include <iostream>

#include "Args.h"
#include "SubcommandInfo.h"

using namespace yabs;
Help::Help() 
    : Subcommand("yabs help")
{}

bool Help::init(Args& args) {
    parser.register_positional("SUBCOMMAND", &subcommand, "subcommand to get help info for");
    return Subcommand::init(args);
}

bool Help::execute() {
    for(auto info : SUBCOMMANDS) {
        if(subcommand == info.name) {
            auto command = info.constructor();
            command->init(Args::null());
            command->print_usage();

            return true;
        }
    }

    std::cerr << "Unkown command `" << subcommand << "`\n";
    print_subcommands();
    return true;
}
