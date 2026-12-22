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
    void clear();
    std::optional<std::string> next();
    std::optional<std::string> peek();

    // HACK: This only kinda sorta works because of how the current implementation of 
    // Args skips the program name, it should probably stop doing that altogether
    inline static Args& null() {
        static Args null = Args(1, nullptr);
        return null;
    }
};

} // namespace yabs
