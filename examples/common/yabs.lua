-------------
--- Types --- 
-------------

---@alias Profile "release"|"debug"
---@alias Version "ANSI C"|"C99"|"C11"|"C17"|"C23"|"C++11"|"C++14"|"C++17"|"C++20"|"C++23"
---@alias OutputType "staticlib"|"dynamiclib"|"executable"
---@alias WaitStep "compiling"|"linking"
---@alias Dir string[]

---@class AppendDirOpt
---@field recursive boolean

---@class WaitOpts
---@field step WaitStep

-----------
--- JOB ---
-----------

---@class job
local job = {}
job.__index = job

--- Get the name of the job
--- @return string
function job:job_name() end

--- Set the language version for the compiler
---@param version Version
function job:set_language_version(version) end

--- Add a new src directory
---@param dir string | Dir
---@param opts? AppendDirOpt
function job:add_src_dir(dir, opts) end

--- Add a new include directory
---@param dir string | Dir
---@param opts? AppendDirOpt
function job:add_include_dir(dir, opts) end

--- Add a new library directory (where the job looks for .a/.lib files to link against)
---@param dir string | Dir
---@param opts? AppendDirOpt
function job:add_lib_dir(dir, opts) end

--- Set the name of the output binary file
---@param name string
function job:set_output_name(name) end

--- Sets the "type" of the output binary file between static lib, dynamic lib and executable
---@param type OutputType
function job:set_output_type(type) end

--- Set the output directory of the executable
---@param dir string | Dir
function job:set_output_dir(dir) end

--- Wait for a job before doing actions on this one
---@param job job
---@param opts WaitOpts
function job:wait_for(job, opts) end

------------
--- Yabs --- 
------------

---@class yabs : job
local yabs = {}
yabs.__index = yabs

--- Create a directory from strings
--- yabs.dir("foo", "bar", "baz") == "./foo/bar/baz/" on linux/macos and ".\foo\bar\baz\" on windows
---@param ... string
---@return Dir
function yabs.dir(...) end

--- Get the current configuration
---@return Profile
function yabs.build_profile() end

--- Create a new job
---@param name string
---@return job
function yabs.create_job(name) end

return yabs
