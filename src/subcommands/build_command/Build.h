#pragma once

#include <vector>

#include "Subcommand.h"
#include "BuildConfig.h"

namespace yabs {

class Build : public Subcommand {
    const std::string DEFAULT_FILE = "build.lua";

protected:
    // Optional arguments
    bool help;
    bool release;
    bool no_lsp;
    bool verbose;
    bool cpp;
    int jobs;
    std::string build_file;

    // Configuration
    BuildConfig config;
    std::vector<BuildConfig> task_configs;

    // Private methods
    bool read_config();
    void set_defaults();

    bool build_program();
public:
    Build(const std::string& name = "yabs build");
    virtual ~Build() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs
