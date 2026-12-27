#include "LuaHandle.h"
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

using namespace yabs;


LuaHandle::LuaHandle() 
    : L(luaL_newstate())
{
    luaL_openlibs(L);
}

LuaHandle::~LuaHandle() {
    lua_close(L);
}
