#pragma once

#include <array>
#include <memory>
#include <string_view>

#include "Subcommand.h"
#include "Build.h"
#include "Init.h"
#include "New.h"
#include "Run.h"
#include "Help.h"
#include "Install.h"
#include "Check.h"
#include "Clean.h"

namespace yabs {

    using SubcommandFactory = std::unique_ptr<Subcommand>(*)();

    template <typename T>
    std::unique_ptr<Subcommand> construct_subcommand() {
        return std::make_unique<T>();
    }

    struct SubcommandInfo {
        std::string_view name;
        std::string_view description;
        SubcommandFactory constructor;
    };

    inline constexpr std::array SUBCOMMANDS {
        SubcommandInfo{
            "help",
            "display the help message of a given subcommand",
            construct_subcommand<Help>,
        },

        SubcommandInfo{
            "init",
            "initialize a directory for a project that uses yabs as the build system",
            construct_subcommand<Init>,
        },

        SubcommandInfo {
            "new",
            "create and initialize a new directory for a project that uses yabs as the build system",
            construct_subcommand<New>,
        },

        SubcommandInfo {
            "check",
            "ensure that the build script is runnable",
            construct_subcommand<Check>,
        },

        SubcommandInfo {
            "build", 
            "build the project on this directory with yabs",
            construct_subcommand<Build>,
        },

        SubcommandInfo {
            "run",
            "build the project on this directory with yabs and then execute the output binary file",
            construct_subcommand<Run>,
        },

        SubcommandInfo {
            "install",
            "install the binary output of the build in release mode",
            construct_subcommand<Install>,
        },

        SubcommandInfo {
            "clean",
            "remove the output and build directories",
            construct_subcommand<Clean>,
        },
    };

    void print_subcommands();

} // namespace yabs
