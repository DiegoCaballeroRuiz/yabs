#pragma once

#include <string>
#include <optional>

namespace yabs {

class Args {
    int argc;
    char **argv;
    std::size_t index;

public:
    Args(int argc, char **argv);

    bool empty();
    std::optional<std::string> next();
    std::optional<std::string> peek();
};

} // namespace yabs
