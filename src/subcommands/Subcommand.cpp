#include "Subcommand.h"

#include <iostream>

using namespace yabs;

Subcommand::Subcommand(std::string name) 
    : parser(name)
{}

bool Subcommand::init(Args& args) {
    if(!parser.parse(args)) {
        parser.print_usage();
        return false;
    }

    return true;
}

bool Subcommand::execute() {
    std::cerr << "Tried to run execute on non implemented subcommand\n";
    return false;
}

void Subcommand::print_usage() const {
    parser.print_usage();
}
