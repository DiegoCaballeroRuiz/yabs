---@class yabs
local yabs = {}
yabs.__index = yabs

---@alias Profile "release"|"debug"
---@alias Version "ANSI C"|"C99"|"C11"|"C17"|"C23"|"C++11"|"C++14"|"C++17"|"C++20"|"C++23"

---@alias Dir string[]

--- Create a directory from strings
--- yabs.dir("foo", "bar", "baz") == "./foo/bar/baz/" on linux/macos and ".\foo\bar\baz\" on windows
---@param ... string
---@return Dir
function yabs.dir(...) end

---@class AppendDirOpt
---@field recursive boolean
local AppendDirOpt = {}
AppendDirOpt.__index = AppendDirOpt

--- Set the language version for the compiler
---@param version Version
function yabs:set_language_version(version) end

--- Add a new src directory
---@param dir string | Dir
---@param opts? AppendDirOpt
function yabs:add_src_dir(dir, opts) end

--- Add a new include directory
---@param dir string | Dir
---@param opts? AppendDirOpt
function yabs:add_include_dir(dir, opts) end

--- Set the output directory of the executable
---@param dir string | Dir
function yabs:set_output_dir(dir) end

--- Get the current configuration
---@return Profile
function yabs:build_profile() end

return yabs
