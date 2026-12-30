#include "BuildAPI.h"

#include <filesystem>
#include <string>

#include "BuildConfig.h"

using namespace yabs;

void lapi::create_yabs_table(BuildConfig* config, bool profile, lua_State* L) {
    lua_newtable(L);

    // "Static" functions to push
    constexpr luaL_Reg funcs[] = {
        {"dir",           lapi::dir},
        {"build_profile", lapi::build_profile},

        {nullptr, nullptr},
    };

    // Methods to push
    constexpr luaL_Reg methods[] = {
        {"set_language_version", lapi::set_language_version},

        {"add_src_dir",     lapi::add_src_dir},
        {"add_include_dir", lapi::add_include_dir},
        {"add_lib_dir",     lapi::add_lib_dir},

        {"set_output_type", lapi::set_output_type},
        {"set_output_name", lapi::set_output_name},
        {"set_output_dir",  lapi::set_output_dir},

        {"set_preferred_compiler", lapi::set_preferred_compiler},

        {nullptr, nullptr},
    };

    // Push "static" functions with access to build profile
    lua_pushboolean(L, profile);
    luaL_setfuncs(L, funcs, 1);

    // Push methods with access to config pointer
    lua_pushlightuserdata(L, config);
    luaL_setfuncs(L, methods, 1);

    // Push table
    lua_setglobal(L, "yabs");
}

int lapi::dir(lua_State* L) {
    const int N_ARGS = lua_gettop(L);

    // Require one arg
    luaL_checkany(L, 1); 

    // Check if everything is a string
    for (int i = 1; i <= N_ARGS; ++i)
        luaL_checkstring(L, i);

    // Build path
    std::filesystem::path path;
    for (int i = 1; i <= N_ARGS; ++i)
        path /= lua_tostring(L, i);

    // Push string
    const std::string result = path.generic_string();
    lua_pushlstring(L, result.data(), result.size());

    return 1;
}

int lapi::build_profile(lua_State* L) {
    bool release = lua_toboolean(L, lua_upvalueindex(1));
    lua_pushstring(L, release ? "release" : "debug");
    return 1;
}

int lapi::set_language_version(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));

    std::size_t version_len = 0;
    const char* version_ptr = luaL_checklstring(L, 2, &version_len);

    std::string version(version_ptr, version_len);

    if(version == "ANSI C") {
        config->language_version = BuildConfig::LanguageVersion::ANSI_C;
    } else if(version == "C99") {
        config->language_version = BuildConfig::LanguageVersion::C99;
    } else if(version == "C11") {
        config->language_version = BuildConfig::LanguageVersion::C11;
    } else if(version == "C17") {
        config->language_version = BuildConfig::LanguageVersion::C17;
    } else if(version == "C23") {
        config->language_version = BuildConfig::LanguageVersion::C23;
    } else if(version == "C++11") {
        config->language_version = BuildConfig::LanguageVersion::CPP_11;
    } else if(version == "C++14") {
        config->language_version = BuildConfig::LanguageVersion::CPP_14;
    } else if(version == "C++17") {
        config->language_version = BuildConfig::LanguageVersion::CPP_17;
    } else if(version == "C++20") {
        config->language_version = BuildConfig::LanguageVersion::CPP_20;
    } else if(version == "C++23") {
        config->language_version = BuildConfig::LanguageVersion::CPP_23;
    }

    else return luaL_argerror(L, 2, "unknown language version");

    return 0;
}

static BuildConfig::AppendDir read_append_dir(lua_State* L) {
    // Getting dir name
    std::size_t dir_len = 0;
    const char* dir_ptr = luaL_checklstring(L, 2, &dir_len);
    std::filesystem::path dir(std::string(dir_ptr, dir_len));

    // Geting dir opts
    BuildConfig::AppendDir::Opts opts{true}; // Recursive by default
    if(!lua_isnoneornil(L, 3)) {
        luaL_checktype(L, 3, LUA_TTABLE);
        lua_getfield(L, 3, "recursive");

        if (!lua_isnil(L, -1)) {
            luaL_checktype(L, -1, LUA_TBOOLEAN);
            opts.recursive = lua_toboolean(L, -1);
        }

        lua_pop(L, 1);
    }

    return BuildConfig::AppendDir{dir, opts};
}

int lapi::add_src_dir(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));
    config->src_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::add_include_dir(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));
    config->include_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::add_lib_dir(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));
    config->lib_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::set_output_type(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));

    std::size_t type_len = 0;
    const char* type_ptr = luaL_checklstring(L, 2, &type_len);

    std::string type(type_ptr, type_len);

    if(type == "executable") {
        config->output_type = BuildConfig::OutputType::Executable;
    }
    else if(type == "staticlib") {
        config->output_type = BuildConfig::OutputType::StaticLibrary;
    }
    else if(type == "dynamiclib") {
        config->output_type = BuildConfig::OutputType::DynamicLibrary;
    }

    else return luaL_argerror(L, 2, "unknown output type. Valid types are `executable`, `staticlib` and `dynamiclib`");

    return 0;
}

int lapi::set_output_name(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));

    std::size_t name_len = 0;
    const char* name_ptr = luaL_checklstring(L, 2, &name_len);

    config->output_name = std::string(name_ptr, name_len);
    return 0;
}

int lapi::set_output_dir(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));

    std::size_t dir_len = 0;
    const char* dir_ptr = luaL_checklstring(L, 2, &dir_len);

    config->output_dir = std::filesystem::path(std::string(dir_ptr, dir_len));
    return 0;
}

int lapi::set_preferred_compiler(lua_State* L) {
    BuildConfig* config = static_cast<BuildConfig*>(lua_touserdata(L, lua_upvalueindex(1)));

    std::size_t comp_len = 0;
    const char* comp_ptr = luaL_checklstring(L, 2, &comp_len);

    config->preferred_compiler = std::string(comp_ptr, comp_len);
    return 0;
}
