#include "BuildAPI.h"
#include "lauxlib.h"

#include <cstddef>
#include <filesystem>
#include <string>

using namespace yabs;

void lapi::create_yabs_table(TaskCollection* tasks, bool profile, lua_State* L) {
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

        {"create_task", lapi::create_task},
        {"depends_on", lapi::depends_on},

        {nullptr, nullptr},
    };

    // Push task name and set it to "default"
    lua_pushstring(L, "default");
    lua_setfield(L, -2, "name");

    // Push "static" functions with access to build profile
    lua_pushboolean(L, profile);
    luaL_setfuncs(L, funcs, 1);

    // Push methods with access to tasks configuration pointer
    lua_pushlightuserdata(L, tasks);
    luaL_setfuncs(L, methods, 1);

    // Push table
    lua_setglobal(L, "yabs");
}

std::string get_task_name(lua_State *L, int index = 1) {
    // Check if it's a table
    luaL_checktype(L, index, LUA_TTABLE);

    const char* name_ptr;
    std::size_t name_len;

    lua_getfield(L, index, "name");
    if (!lua_isnil(L, -1)) {
        luaL_checktype(L, -1, LUA_TSTRING);
        name_ptr = lua_tolstring(L, -1, &name_len);
    }

    lua_pop(L, 1);

    return std::string(name_ptr, name_len);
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
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    std::size_t version_len = 0;
    const char* version_ptr = luaL_checklstring(L, 2, &version_len);

    std::string version(version_ptr, version_len);

    if(version == "ANSI C") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::ANSI_C;
    } else if(version == "C99") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::C99;
    } else if(version == "C11") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::C11;
    } else if(version == "C17") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::C17;
    } else if(version == "C23") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::C23;
    } else if(version == "C++11") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::CPP_11;
    } else if(version == "C++14") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::CPP_14;
    } else if(version == "C++17") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::CPP_17;
    } else if(version == "C++20") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::CPP_20;
    } else if(version == "C++23") {
        tasks->at(task_name).language_version = BuildConfig::LanguageVersion::CPP_23;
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
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);
    tasks->at(task_name).src_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::add_include_dir(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);
    tasks->at(task_name).include_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::add_lib_dir(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);
    tasks->at(task_name).lib_dirs.push_back(read_append_dir(L));

    return 0;
}

int lapi::set_output_type(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    std::size_t type_len = 0;
    const char* type_ptr = luaL_checklstring(L, 2, &type_len);

    std::string type(type_ptr, type_len);

    if(type == "executable") {
        tasks->at(task_name).output_type = BuildConfig::OutputType::Executable;
    }
    else if(type == "staticlib") {
        tasks->at(task_name).output_type = BuildConfig::OutputType::StaticLibrary;
    }
    else if(type == "dynamiclib") {
        tasks->at(task_name).output_type = BuildConfig::OutputType::DynamicLibrary;
    }

    else return luaL_argerror(L, 2, "unknown output type. Valid types are `executable`, `staticlib` and `dynamiclib`");

    return 0;
}

int lapi::set_output_name(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    std::size_t name_len = 0;
    const char* name_ptr = luaL_checklstring(L, 2, &name_len);

    tasks->at(task_name).output_name = std::string(name_ptr, name_len);
    return 0;
}

int lapi::set_output_dir(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    std::size_t dir_len = 0;
    const char* dir_ptr = luaL_checklstring(L, 2, &dir_len);

    tasks->at(task_name).output_dir = std::filesystem::path(std::string(dir_ptr, dir_len));
    return 0;
}

int lapi::set_preferred_compiler(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    std::size_t comp_len = 0;
    const char* comp_ptr = luaL_checklstring(L, 2, &comp_len);

    tasks->at(task_name).preferred_compiler = std::string(comp_ptr, comp_len);
    return 0;
}

int lapi::create_task(lua_State* L) {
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

    // Push task name and set it to "default"
    const char* name = luaL_checkstring(L, 2);

    // Create the task BuildConfig
    auto* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    tasks->try_emplace(name, name);

    lua_newtable(L);
    lua_pushstring(L, name);
    lua_setfield(L, -2, "name");

    lua_pushvalue(L, lua_upvalueindex(1));
    luaL_setfuncs(L, methods, 1);

    return 1;
}

int lapi::depends_on(lua_State* L) {
    TaskCollection* tasks = static_cast<TaskCollection*>(lua_touserdata(L, lua_upvalueindex(1)));
    std::string task_name = get_task_name(L);

    // Check if everything is a job
    const int N_ARGS = lua_gettop(L);
    for (int i = 2; i <= N_ARGS; ++i) {
        luaL_checktype(L, i, LUA_TTABLE);
    }

    for (int i = 2; i <= N_ARGS; ++i) {
        std::string dependency_name = get_task_name(L, i);
        std::size_t id = tasks->at(dependency_name).get_id();
        tasks->at(task_name).add_dependency(id);
    }

    return 0;
}
