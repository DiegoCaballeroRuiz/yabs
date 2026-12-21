#include "Subcommands.h"

#include <iostream>

#include "ArgParser.h"

using namespace yabs;

bool yabs::subcommand_run(yabs::Args &args) {
    ArgParser parser("yabs run");

    bool release = false;
    parser.register_flag("--release", &release, "compile in release mode (optimizations and stripped debug info)");

    int jobs = 1;
    parser.register_flag("-j", &jobs, "Number of parallel jobs to compile with");

    if(!parser.parse(args)) {
        parser.print_usage();
        return false;
    }

    std::cerr << "TODO: subcommand run not implemented\n";
    return false;
}
