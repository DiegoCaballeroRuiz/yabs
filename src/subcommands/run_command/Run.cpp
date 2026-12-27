#include "Run.h"

#include <iostream>

using namespace yabs;

Run::Run() 
    : Build("yabs run") 
{}

bool Run::init(Args& args) {
    return Build::init(args);
}

bool Run::execute() {
    std::cerr << "TODO: subcommand run not implemented\n";
    return false;

    // if(!Build::execute()) {
    //     return false;
    // }
    //
    // Run the binary output
}
