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

    bool empty() const;
    void clear();
    void restore();

    std::optional<std::string> next();
    std::optional<std::string> peek() const;

    inline static Args& null() {
        static Args null = Args(0, nullptr);
        return null;
    }
};

} // namespace yabs
