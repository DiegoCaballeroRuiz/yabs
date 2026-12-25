#include "Build.h"

#include <iostream>

#include "ArgParser.h"

using namespace yabs;


Build::Build(const std::string& name) 
    : Subcommand(name), help(false), release(false), jobs(1)
{}

bool Build::init(Args& args) {
    parser.register_flag("--help", &help, "print this message");
    parser.register_flag("--release", &release, "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("-j", &jobs, "Number of parallel jobs to compile with");

    return Subcommand::init(args);
}

bool Build::execute() {
    std::cerr << "TODO: subcommand build not implemented\n";
    return false;
}
