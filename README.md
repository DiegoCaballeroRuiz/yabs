# yabs - Yet another build system
`yabs` will be a C/C++ build system that uses lua scripts as build recipes. It is meant to be simple to use for simple projects, just because writing a couple lines of lua is easier for me than writing a makefile.

## Desired features
- Sane defaults: Being able to write a generic build script in very few lines of lua using default configuration options
- Platform agnostic: Compiles code for *Linux*, *Windows* and *MacOS*.
- Recursive inclusion of include directories.
- Recursive building of .c and .cpp files.
- Generation of `compile-commands.json` files for the clangd language server.
    - Automatic generation of a `.clangd` file aswell.
- Dependency management via git repos.

## Other goals
- Small codebase.
- Dependency free (outside of lua, of course).
- Simple documentation hosted on the github wiki or github pages.
- Compiler centric: vendoring lua and yabs in a project would allow building it with only a C++ compiler.
- Faster than `CMake` (hopefully).
- Self hosting as an option for the user: allowing building `yabs` with `yabs`.
- Actually finishing this project :p.

## Maybes
- Wtiting it using only C++11 features to make it more portable (will try).
- Writing it in C instead of C++ to make it more portable (not that interested).
