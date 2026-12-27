#pragma once

#include <lua.hpp>

namespace yabs {

class LuaHandle {
    lua_State* L;

public:
    LuaHandle();
    ~LuaHandle();

    lua_State* state() const;
};

} // namespace yabs 

