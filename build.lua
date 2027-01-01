-- Create a task for lua compilation
local lua_task = yabs:create_task("lua")

lua_task:set_language_version("ANSI C")

local lua_src = yabs.dir("vendor", "lua-5.5.1", "src")
lua_task:add_src_dir(lua_src, { recursive = false })
lua_task:add_include_dir(lua_src, { recursive = false })

lua_task:set_output_name(lua_task.name)
lua_task:set_output_type("staticlib")
lua_task:set_output_dir(yabs.dir("lib", yabs.build_profile()))

-- Moving onto the default task
yabs:set_language_version("C++17")

yabs:add_src_dir("src")
yabs:add_include_dir("src")
yabs:add_include_dir(lua_src, { recursive = false })

yabs:add_lib_dir(yabs.dir("lib", yabs.build_profile()), { recursive = false })

yabs:set_output_name("yabs")
yabs:set_output_type("executable")
yabs:set_output_dir(yabs.dir("target", yabs.build_profile()))

-- Ensure yabs only starts building after the lua static library is built
yabs:depends_on(lua_task)
