#pragma once

#include <string>

#include "Args.h"
#include "Check.h"

namespace yabs {

class Clean : public Check {

    // Optional arguments
    std::string build_dir;
public:
    Clean();
    ~Clean() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs 
