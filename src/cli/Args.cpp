#include "Args.h"
#include <optional>

using namespace yabs;

Args::Args(int argc, char **argv) 
    : argc(argc), argv(argv), index(0)
{}

bool
Args::empty() const {
    return index >= argc;
}

void 
Args::clear() {
    index = argc;
}

void 
Args::restore() {
    index = 0;
}

std::optional<std::string>
Args::next() {
    if(index >= argc) return std::nullopt;
    return std::string(argv[index++]);
}

std::optional<std::string>
Args::peek() const {
    if(index+1 >= argc) return std::nullopt;
    return std::string(argv[index+1]);
}
