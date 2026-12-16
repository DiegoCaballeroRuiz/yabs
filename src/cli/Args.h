#pragma once

#include <string>

#include "Fallible.h"

namespace yabs {

class Args {
    int argc;
    char **argv;
    std::size_t index;

public:
    Args(int argc, char **argv);

    bool empty();
    Fallible<std::string> next();
    Fallible<std::string> peek();
};

} // namespace yabs
