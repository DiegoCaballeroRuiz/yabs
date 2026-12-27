#pragma once

#include "Subcommand.h"

namespace yabs {

class Init : public Subcommand {
protected:
    // Positional arguments
    std::string dir_name;

    // Optional arguments
    bool help;
    bool no_example;
    bool no_repo;
    bool commit;
    bool no_lsp;
    bool cpp;
    std::string branch_name;

public:
    Init(const std::string& name = "yabs init");
    virtual ~Init() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs
