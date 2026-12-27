#include "Install.h"
#include "Build.h"
#include "Utils.h"

using namespace yabs;


Install::Install() 
    : Build("yabs install"), prefix("~/.yabs/bin/")
{
}

bool Install::init(Args& args) {
    parser.register_flag("--prefix", &prefix, "set the install prefix for the binary");

    bool ok = Build::init(args);

    // Always build in release mode
    parser.unregister_flag("--release");
    release = true;

    return ok;
}

bool Install::execute() {
    if(help) {
        print_usage();
        return true;
    }

    print_error("TODO: subcommand install not implemented");
    return false;

    // Build the app in release mode
    // Build::execute();

    // Copy the output to prefix/app_name
    // TODO
}
