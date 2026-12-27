#include "LuaHandle.h"

#include <lua.hpp>

using namespace yabs;

LuaHandle::LuaHandle() 
    : L(luaL_newstate())
{
    luaL_openlibs(L);
}

LuaHandle::~LuaHandle() {
    lua_close(L);
}

lua_State* LuaHandle::state() const {
    return L;
}
