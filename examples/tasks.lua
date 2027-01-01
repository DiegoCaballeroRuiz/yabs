-- The `yabs` table by default has **two modes**
-- 1. Library mode: methods accessed via the `.` operator
-- 2. task mode:    methods accessed via the `:` operator
--
-- the yabs table acts as its own build unit (task) for simplicity when a project might have only one
-- we refer to this as the **default task**
--
-- all the methods that change metadata of the table `: methods` are task methods common between all tasks
-- to introduce a new task simply use
-- ```
-- local task = yabs:create_task()
-- ```
--
-- This method in the future might be turned into a library style function, so: `yabs.create_task()`
-- so be aware of the possible breaking changes that might appear in your configurations
--
-- and begin the configuration of the newly aquired task object. 
--
-- Find an example of how to use a task below:
local yabs = require("common.yabs")

-- Create a task for lua, the task name is mandatory. The name of the default task is "default"
local lua_task = yabs:create_task("lua");

-- Build lua with ANSI C (minimum required)
lua_task:set_language_version("ANSI C")

-- Set the source and include directories as the lua source code dir
local lua_src = yabs.dir("vendor", "lua-5.5.1", "src")
lua_task:add_src_dir(lua_src, { recursive = false })
lua_task:add_include_dir(lua_src, { recursive = false })

-- Make the program build output `lib/lua.a` on linux/macOS and `lib/lua.lib` on Windows
-- This would already happen because the task is called "lua" and the default value of this field is the task name
lua_task:set_output_name(lua_task.name)
lua_task:set_output_type("staticlib")
lua_task:set_output_dir("lib")

-- Moving onto the default task
-- If you are not familiar with these options check `basic.lua`

yabs:set_language_version("C++17")

yabs:add_src_dir("src")
yabs:add_include_dir("src")
yabs:add_include_dir(lua_src, { recursive = false })

yabs:add_lib_dir("lib", { recursive = false })

yabs:set_output_name("yabs")
yabs:set_output_type("executable")
yabs:set_output_dir(yabs.dir("target", yabs.build_profile()))

-- The default task will now wait for `lua_task` to be done building before starting the library linking step
yabs:depends_on(lua_task)
