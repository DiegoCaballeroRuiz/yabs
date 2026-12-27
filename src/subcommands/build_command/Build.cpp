#include "Build.h"

#include <filesystem>
#include <lua.hpp>

#include "ArgParser.h"
#include "BuildConfig.h"
#include "LuaHandle.h"
#include "Utils.h"

using namespace yabs;

Build::Build(const std::string &name)
    : Subcommand(name), help(false), release(false), no_lsp(false), jobs(1),
      build_file("build.lua"), config()
{}

bool Build::init(Args& args) {
    parser.register_flag("--help",    &help,       "print this message");
    parser.register_flag("--release", &release,    "compile in release mode (optimizations and stripped debug info)");
    parser.register_flag("-j",        &jobs,       "Number of parallel jobs to compile with");
    parser.register_flag("--no-lsp",  &no_lsp,     "Don't generate a `compile_commands.json` file");
    parser.register_flag("--file",    &build_file, "the name of the build script file (build.lua by default)");

    return Subcommand::init(args);
}

bool create_yabs_table(lua_State* L) {
    print_todo("create_yabs_table not implemented");
    return false;
}

bool Build::execute() {
    if(!std::filesystem::exists(build_file)) {
        print_error("build file with name `", build_file, "` not found");
        return false;
    }

    LuaHandle lua;
    lua_State* L = lua.state();

    if(!create_yabs_table(L)) {
        print_error("Failed to build the yabs lua API");
        return false;
    };

    if(luaL_dofile(L, build_file.c_str()) != LUA_OK) {
        print_error("Failed to run build script: ");
        luaL_error(L, "%s\n", lua_tostring(L, -1));
        return false;
    }

    print_todo("subcommand build not implemented");
    return false;
}

