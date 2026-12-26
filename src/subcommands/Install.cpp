#include "Install.h"
#include "Build.h"
#include "Utils.h"

using namespace yabs;


Install::Install() 
    : Build("yabs install"), prefix("~/.yabs/bin/")
{
    // Always in release mode
    parser.unregister_flag("--release");
    release = true;
}

bool Install::init(Args& args) {
    parser.register_flag("--prefix", &prefix, "set the install prefix for the binary");

    return Build::init(args);
}

bool Install::execute() {
    print_error("TODO: subcommand install not implemented");
    return false;

    // Build the app in release mode
    // Build::execute();

    // Copy the output to prefix/app_name
    // TODO
}
