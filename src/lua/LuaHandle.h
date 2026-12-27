#pragma once

#include <lua.h>

namespace yabs {

class LuaHandle {
    lua_State* L;

public:
    LuaHandle();
    ~LuaHandle();
};

} // namespace yabs 

