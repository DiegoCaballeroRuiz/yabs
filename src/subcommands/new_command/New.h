#pragma once

#include "Init.h"

namespace yabs {

class New : public Init {
public:
    New();
    ~New() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs
