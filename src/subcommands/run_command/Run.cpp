#include "Run.h"

#include "Utils.h"

using namespace yabs;

Run::Run() 
    : Build("yabs run") 
{}

bool Run::init(Args& args) {
    return Build::init(args);
}

bool Run::execute() {
    print_todo("subcommand run not implemented\n");
    return false;

    // TODO:
    // if(!Build::execute()) {
    //     return false;
    // }
    //
    // Run the binary output
}
