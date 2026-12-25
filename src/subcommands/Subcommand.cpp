#include "Subcommand.h"

#include <iostream>

using namespace yabs;

Subcommand::Subcommand(const std::string& name) 
    : parser(name)
{}

bool Subcommand::init(Args& args) {
    return parser.parse(args);
}

bool Subcommand::execute() {
    std::cerr << "Tried to run execute on non implemented subcommand\n";
    return false;
}

void Subcommand::print_usage() const {
    parser.print_usage();
}

void Subcommand::print_errors() {
    parser.print_errors();
}
