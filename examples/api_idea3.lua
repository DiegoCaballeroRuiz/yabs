return {
    -- Set version of the language for the compiler
    -- Defaults to `C99` or `C++11` depending of it it finds a .cpp file or not
    language_version = "C++11",

    -- Set target executable name
    -- Defaults to the name of the directory where the `yabs.lua` script sits
    executable_name = "yabs",

    -- Add source code directories (you can add more than one, it recurses inside them)
    -- Defaults to `src/`
    add_src_dirs = "src",

    -- Add include directories with .h/.hpp files (you can add more than one, it recurses inside them)
    -- Defaults to `src/` and `include/` 
    add_include_dirs = "src", "include",

    -- Create a directory for the final executable (in this case at target/debug or target/release)
    -- Defaults to `target/debug` for debug builds and `target/release` for release builds
    output_dir = "target" .. BUILD_PROFILE,
}
