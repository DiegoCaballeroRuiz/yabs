#pragma once

#include "Build.h"

namespace yabs {

class Run : public Build {
public:
    Run();
    ~Run() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs
