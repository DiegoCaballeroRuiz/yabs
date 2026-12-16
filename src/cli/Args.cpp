#include "Args.h"

using namespace yabs;

Args::Args(int argc, char **argv) 
    : argc(argc), argv(argv), index(0)
{}


bool 
Args::empty() {
    return index >= argc;
}


Fallible<std::string> 
Args::next() {
    if(index >= argc) return fail<std::string>("No more args!");
    return ok(std::string(argv[index++]));
}

Fallible<std::string> 
Args::peek() {
    if(index+1 >= argc) return fail<std::string>("No more args!");
    return ok(std::string(argv[index+1]));
}
