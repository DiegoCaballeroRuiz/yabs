#pragma once

#include <string>

#include "Args.h"
#include "BuildConfig.h"
#include "Subcommand.h"

namespace yabs {

class Check : public Subcommand {
    // Private methods
    void set_defaults();
protected:
    // Constants
    const std::string DEFAULT_BUILDSCRIPT = "build.lua";
    const std::string DEFAULT_BUILDDIR    = "build";

    // Optional arguments
    bool help;
    bool release;
    bool verbose;
    bool cpp;
    std::string build_file;

    // Configuration
    TaskCollection task_configuration;
public:
    Check(const std::string name = "yabs check");
    ~Check() = default;

    virtual bool init(Args& args) override;
    virtual bool execute() override;
};

} // namespace yabs 
