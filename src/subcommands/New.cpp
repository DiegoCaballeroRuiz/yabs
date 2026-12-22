#include "New.h"

#include <iostream>

using namespace yabs;

New::New() 
    : Init("yabs new")
{}

bool New::init(Args& args) {
    return Init::init(args);
}

bool New::execute() {
    std::cerr << "TODO: subcommand new not implemented\n";
    return false;

    // Create directory with name `dir_name`
    // return Init::execute
}
