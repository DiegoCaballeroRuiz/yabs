#pragma once

#include "ArgParser.h"
#include "Args.h"

namespace yabs {

class Subcommand {
protected:
    ArgParser parser;

public:
    Subcommand(const std::string& name);
    virtual ~Subcommand() = default;

    virtual bool init(Args& args);
    virtual bool execute();

    void print_usage() const;
    void print_errors();
};

} // namespace yabs
