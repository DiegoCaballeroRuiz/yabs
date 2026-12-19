local yabs = require("common.yabs")

-- Set version of the language for the compiler
-- If nothing is provided it sets either "C99" or "C++11" depending on if there are cpp files present
yabs:set_language_version("C++23")

-- Add a source code directory (recurses by defalut)
-- If nothing is provided adds `src/`
yabs:add_src_dir("src")
yabs:add_src_dir(".", { recursive = false })

-- Add an include directory with .h/.hpp files (it recurses by default)
-- If nothing is provided, adds `src/` and `include/` 
yabs:add_include_dir("src")
yabs:add_include_dir(yabs.dir("vendor", "lua"), {recursive = false})

-- Set the type of the output binary file to be an executable file, a static library or a dynamic library
-- This automatically sets the file extension aswell for every operating system
-- If nothing is provided, it sets the type as executable
yabs:set_output_type("executable")

--- Set the name of the output binary file (extension is automatically provided by yabs)
--- If nothing is provided, it sets the name of the directory where the build script sits as the output name
yabs:set_output_name("basic")

-- Create a directory for the output binary file (in this case at target/debug or target/release)
-- If nothing is provided, sets `target/debug` for debug builds and `target/release` for release builds
yabs:set_output_dir(yabs.dir("target", yabs.build_profile()))
