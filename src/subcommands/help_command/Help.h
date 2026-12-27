#pragma once

#include "Subcommand.h"

namespace yabs {

class Help : public Subcommand {
protected:
    // Positional arguments
    std::string subcommand;

public:
    Help();
    ~Help() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs
