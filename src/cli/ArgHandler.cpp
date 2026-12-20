#include "ArgHandler.h"

#include <cassert>
#include <iostream>
#include <variant>

using namespace yabs;

ArgHandler::ArgHandler(const std::string& program_name) 
    : program_name(program_name), positional(), flags() 
{}

void 
ArgHandler::print_usage() {
    std::cout << "Usage: " << program_name;
    for(auto arg : positional)
        std::cout << " <" << arg.name << ">";

    if(!flags.empty()) std::cout << " (OPTION)...";

    if(!positional.empty()) {
        std::cout << "\n\n";

        std::cout << "Required arguments:\n";
        for(auto arg : positional) 
            std::cout << "    " << arg.name << ": " << arg.description << "\n";
    }

    if(!flags.empty()) {
        std::cout << "\n\n";

        std::cout << "Optional arguments: \n";
        for(auto flag : flags)
            std::cout << "    " << flag.first << ": " << flag.second.description << "\n";
    }

    std::cout << "\n";
}

bool 
ArgHandler::handle_positional(Args& args) {
    for(auto& required : positional) {
        auto arg = args.next();
        if(!arg) {
            std::cerr << "ERROR: failed to provide a value for required argument `" << required.name << "`\n";
            return false;
        }

        *required.value = *arg;
    }

    return true;
}

bool 
ArgHandler::handle_flags(Args& args) {
    while(auto flag_name = args.next()) {
        if(!flags.count(*flag_name)) {
            std::cerr << "ERROR: Unkown flag `" << *flag_name << "`\n";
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
                std::cerr << "ERROR: Failed to provide a value for integer flag `" << *flag_name << "`";
                return false;
            }
        }

        // String flags
        else if (auto* value = std::get_if<std::string*>(&slot.value)) {
            if(auto provided = args.next()) {
                **value = *provided;
            } else {
                std::cerr << "ERROR: Failed to provide a value for integer flag `" << *flag_name << "`";
                return false;
            }
        }
    }

    return true;
}

bool
ArgHandler::handle(Args& args) {
    if(!handle_positional(args)) return false;
    return handle_flags(args);
}

void 
ArgHandler::register_positional(const std::string& name, std::string* value, const std::string& description) {
    positional.push_back(PositionalSlot{name, value, description});
}
