#include "Init.h"

#include <iostream>

using namespace yabs;

Init::Init(std::string name) 
    : Subcommand(name), help(false), no_example(false), no_repo(false)
{}

bool Init::init(Args& args) {
    parser.register_positional("DIR", &dir_name, "The directory to initialize");

    parser.register_flag("--help", &help, "print this message");
    parser.register_flag("--no-repo", &no_repo, "do not initialize a git repository or create a .gitignore file");
    parser.register_flag("--no-example", &no_example, "do not create an example `build.lua` file");

    return Subcommand::init(args);
}

bool Init::execute() {
    std::cerr << "TODO: subcommand init not implemented\n";
    return false;
}
