-- The `yabs` table by default has **two modes**
-- 1. Library mode: methods accessed via the `.` operator
-- 2. Job mode:     methods accessed via the `:` operator
--
-- the yabs table acts as its own build unit for simplicity when a project might have only one job,
-- we refer to this as the **default job**
--
-- all the methods that change metadata of the table `: methods` are job methods common between all jobs
-- to introduce a new job simply use
-- ```
-- local job = yabs.create_job()
-- ```
--
-- and begin the configuration of the newly aquired job object. 
--
-- Find an example of how to use a job below:
local yabs = require("common.yabs")

-- Create a job for lua, the job name is mandatory. The name of the default job is "default"
local lua_job = yabs.create_job("lua");

-- Build lua with ANSI C (minimum required)
lua_job:set_language_version("ANSI C")

-- Set the source and include directories as the lua source code dir
local lua_src = yabs.dir("vendor", "lua-5.5.1", "src")
lua_job:add_src_dir(lua_src, { recursive = false })
lua_job:add_include_dir(lua_src, { recursive = false })

-- Make the program build output `lib/lua.a` on linux/macOS and `lib/lua.lib` on Windows
lua_job:set_output_name(lua_job:job_name())
lua_job:set_output_type("staticlib")
lua_job:set_output_dir("lib")

-- Moving onto the default job
-- If you are not familiar with these options check `basic.lua`

yabs:set_language_version("C++11")

yabs:add_src_dir("src")
yabs:add_include_dir("src")
yabs:add_include_dir(lua_src, { recursive = false })

yabs:add_lib_dir(yabs.dir("lib"), { recursive = false })

yabs:set_output_name("yabs")
yabs:set_output_type("executable")
yabs:set_output_dir(yabs.dir("target", yabs.build_profile()))

-- The default job will now wait for `lua_job` to be done building before starting the linking step
yabs:wait_for(lua_job, { step = "linking" })
