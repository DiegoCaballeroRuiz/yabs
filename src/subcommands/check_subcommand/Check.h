#pragma once

#include <string>

#include "Args.h"
#include "BuildConfig.h"
#include "Subcommand.h"

namespace yabs {

class Check : public Subcommand {
    // Constants
    const std::string DEFAULT_FILE = "build.lua";

    // Private methods
    void set_defaults();
protected:
    // Optional arguments
    bool help;
    bool release;
    bool verbose;
    bool cpp;
    std::string build_file;

    // Configuration
    BuildConfig config;
    std::vector<BuildConfig> task_configs;
public:
    Check(const std::string name = "yabs check");
    ~Check() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs 
