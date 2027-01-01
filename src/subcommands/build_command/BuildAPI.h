#pragma once

#include <lua.hpp>

#include "BuildConfig.h"

namespace yabs {

namespace lapi {

// Registering
void create_yabs_table(TaskCollection* tasks, bool profile, lua_State* L);

// "Static" functions
int dir(lua_State* L);
int build_profile(lua_State* L);
// TODO: int create_task(lua_State* L);

// Methods
int set_language_version(lua_State* L);

int add_src_dir(lua_State* L);
int add_include_dir(lua_State* L);
int add_lib_dir(lua_State* L);

int set_output_type(lua_State* L);
int set_output_name(lua_State* L);
int set_output_dir(lua_State* L);

int set_preferred_compiler(lua_State* L);

// TODO: int depends_on(lua_State* L);

} // namespace lapi 

} // namespace yabs 
