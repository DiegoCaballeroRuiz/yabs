#pragma once

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>
#include <sstream>

#include "Args.h"

namespace yabs {

class ArgParser {
    using FlagType = std::variant<std::string*, int*, bool*>;
    struct FlagSlot {
        std::string description;
        FlagType value;
    };
    using FlagMap = std::unordered_map<std::string, FlagSlot>;

    struct PositionalSlot {
        std::string  name;
        std::string* value;
        std::string  description;
    };

    std::string program_name;
    std::vector<PositionalSlot> positional;
    FlagMap flags;

    std::stringstream error_log;

    bool parse_positional(Args& args);
    bool parse_flags(Args& args);
public:
    ArgParser(const std::string& program_name);

    void print_usage() const;
    void print_errors();

    bool parse(Args& args);

    void register_positional(const std::string& name, std::string* value, const std::string& description);

    template<class T>
    void register_flag(const std::string& name, T* value, const std::string& description) {
        flags[name] = FlagSlot{description, value};
    }

    void unregister_flag(const std::string& name);
};

} // namespace yabs
