#pragma once

#include "Init.h"
#include "Subcommand.h"

namespace yabs {

class New : public Init {
public:
    New();
    ~New() = default;

    bool init(Args& args) override;
    bool execute() override;

    inline static Subcommand construct() {
        return New();
    }
};

} // namespace yabs
