#pragma once

#include "Build.h"

namespace yabs {

class Run : public Build {
#ifdef _WIN32
    const std::string EXECUTABLE_EXTENSION = ".exe";
#else
    const std::string EXECUTABLE_EXTENSION = "";
#endif
public:
    Run();
    ~Run() = default;

    bool init(Args& args) override;
    bool execute() override;
};

} // namespace yabs
