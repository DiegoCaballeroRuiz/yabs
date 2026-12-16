#include <string>

#include "Fallible.h"

namespace yabs {

class Args {
    int argc;
    char **argv;
    std::size_t index;

public:
    Args(int argc, char **argv);

    Fallible<std::string> next();
};

} // namespace yabs
