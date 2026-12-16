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

-- Create a directory for the final executable (in this case at target/debug or target/release)
-- If nothing is provided, sets `target/debug` for debug builds and `target/release` for release builds
yabs:set_output_dir(yabs.dir("target", yabs:build_profile()))
