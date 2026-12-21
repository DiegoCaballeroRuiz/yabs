#include <array>
#include <string_view>

#include "Args.h"

namespace yabs {

    using SubcommandFunc = bool (*)(Args &);

    struct Subcommand {
        std::string_view name;
        std::string_view description;
        SubcommandFunc func;
    };

    bool subcommand_init(Args &args);
    bool subcommand_new(Args &args);
    bool subcommand_build(Args &args);
    bool subcommand_run(Args &args);

    inline constexpr std::array SUBCOMMANDS{
        yabs::Subcommand{
            "init",
            "initialize a directory for a project that uses yabs as the build system",
            subcommand_init
        },

        yabs::Subcommand {
            "new",
            "create and initialize a new directory for a project that uses yabs as the build system",
            subcommand_new
        },

        yabs::Subcommand {
            "build", 
            "build the project on this directory with yabs",
            subcommand_build
        },

        yabs::Subcommand {
            "run",
            "build the project on this directory with yabs and then execute the output binary file",
            subcommand_run,
        },
    };

    void print_subcommands();

} // namespace yabs
