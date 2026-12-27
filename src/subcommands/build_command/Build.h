#pragma once

#include "Subcommand.h"
#include "BuildConfig.h"

namespace yabs {

class Build : public Subcommand {
protected:
    // Optional arguments
    bool help;
    bool release;
    bool no_lsp;
    int jobs;
    std::string build_file;

    // Configuration
    BuildConfig config;
public:
    Build(const std::string& name = "yabs build");
    virtual ~Build() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs
