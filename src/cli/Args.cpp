#include "Args.h"
#include <optional>

using namespace yabs;

Args::Args(int argc, char **argv) 
    : argc(argc-1), argv(argv+1), index(0)
{}


bool 
Args::empty() {
    return index >= argc;
}

void 
Args::clear() {
    index = argc;
}

std::optional<std::string>
Args::next() {
    if(index >= argc) return std::nullopt;
    return std::string(argv[index++]);
}

std::optional<std::string>
Args::peek() {
    if(index+1 >= argc) return std::nullopt;
    return std::string(argv[index+1]);
}
