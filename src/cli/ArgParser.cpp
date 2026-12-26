#include "ArgParser.h"
#include "Utils.h"

#include <cassert>
#include <iostream>
#include <variant>

using namespace yabs;

ArgParser::ArgParser(const std::string& program_name) 
    : program_name(program_name), positional(), flags() 
{}

void 
ArgParser::print_usage() const {
    std::cout << "Usage: " << program_name;
    for(auto arg : positional)
        std::cout << " <" << arg.name << ">";

    if(!flags.empty()) std::cout << " (OPTION)...";

    if(!positional.empty()) {
        std::cout << "\n\n";

        std::cout << "Required arguments:\n";
        for(auto arg : positional) 
            print_param(arg.name, arg.description);
    }

    if(!flags.empty()) {
        std::cout << "\n\n";

        std::cout << "Optional arguments: \n";
        for(auto [flag_name, flag_slot] : flags)
            print_param(flag_name, flag_slot.description);
    }

    std::cout << "\n";
}

void 
ArgParser::print_errors() {
    std::cerr << error_log.str();
    error_log.clear();
}

bool 
ArgParser::parse_positional(Args& args) {
    if(positional.empty()) 
        return true;

    for(auto& required : positional) {
        auto arg = args.next();
        if(!arg.has_value()) {
            stream_error(error_log, "failed to provide a value for required argument `", required.name, "`");
            return false;
        }

        *required.value = *arg;
    }

    return true;
}

bool 
ArgParser::parse_flags(Args& args) {
    if(flags.empty()) 
        return true;

    while(auto flag_name = args.next()) {
        if(!flags.count(*flag_name)) {
            stream_error(error_log, "Unkown flag `", *flag_name, "`");
            return false;
        }

        FlagSlot slot = flags[*flag_name];

        // Boolean flags
        if (auto* value = std::get_if<bool*>(&slot.value)) {
            **value = true;
        }

        // Int flags
        else if (auto* value = std::get_if<int*>(&slot.value)){
            if(auto provided = args.next()) {
                **value = std::stoi(*provided);
            } else {
                stream_error(error_log, "Failed to provide a value for integer flag `", *flag_name, "`");
                return false;
            }
        }

        // String flags
        else if (auto* value = std::get_if<std::string*>(&slot.value)) {
            if(auto provided = args.next()) {
                **value = *provided;
            } else {
                stream_error(error_log, "Failed to provide a value for integer flag `", *flag_name, "`");
                return false;
            }
        }
    }

    return true;
}

bool
ArgParser::parse(Args& args) {
    if(!parse_positional(args)) return false;
    return parse_flags(args);
}

void
ArgParser::unregister_flag(const std::string& name) {
    flags.erase(name);
}

void 
ArgParser::register_positional(const std::string& name, std::string* value, const std::string& description) {
    positional.push_back(PositionalSlot{name, value, description});
}
