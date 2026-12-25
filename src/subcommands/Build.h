#pragma once

#include "Subcommand.h"

namespace yabs {

class Build : public Subcommand {
protected:
    // Optional arguments
    bool help;
    bool release;
    int jobs;

public:
    Build(const std::string& name = "yabs build");
    virtual ~Build() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs
