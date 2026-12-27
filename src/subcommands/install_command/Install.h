#pragma once

#include "Build.h"

namespace yabs {

class Install : public Build {
    // Optional arguments
    std::string prefix;
public: 
    Install();
    ~Install() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs 

