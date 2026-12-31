#pragma once

#include "Check.h"

namespace yabs {

class Build : public Check {
    const std::string DEFAULT_FILE = "build.lua";

protected:
    // Optional arguments
    bool no_lsp;
    int jobs;
    std::string build_dir;
public:
    Build(const std::string& name = "yabs build");
    virtual ~Build() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs
