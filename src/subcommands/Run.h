#pragma once

#include "Build.h"
#include "Subcommand.h"

namespace yabs {

class Run : public Build {
public:
    Run();
    ~Run() = default;

    bool init(Args& args) override;
    bool execute() override;

    inline static Subcommand construct() {
        return Run();
    }
};

} // namespace yabs
