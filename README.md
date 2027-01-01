# yabs - Yet another build system
`yabs` is a C/C++ build system that uses lua scripts as build recipes. It is meant to be simple to use for simple projects, just because writing a couple lines of lua is easier for me than writing a makefile, especially as a project grows

## Features
- Sane defaults: you don't even need to provide a build script if you are fine with `yabs`' default behaviour
    - You can also add only overrides to the build script to make it leaner
- Recursive inclusion of include directories. (via `yabs:add_include_dir`)
- Recursive building of .c and .cpp files. (via `yabs:add_src_dir`)
- Initial setup of projects to work with yabs with example build scripts (`yabs init <DIR>`)
- Release and debug profiles, compiling with and without optimizations and debug info (`yabs build (--release)`)
- A declarative task system to build dependencies

## On the roadmap
- Platform agnostic: Compiles code for *Linux*, *Windows* and *MacOS*. (This might actually work, I just haven't tested on platforms other than linux)
- Generation of `compile-commands.json` files for the clangd language server.
    - Automatic generation of a `.clangd` file aswell.
- Asyncronous work for faster builds
- Incremental builds

## Building from source
You can build `yabs` using `cmake`:
```bash
$ git clone https://github.com/DiegoCaballeroRuiz/yabs
$ cd yabs
$ cmake -B build
$ cmake --build build
```

Or since version 0.2.0: the task update, you can build `yabs` with itself!
```bash
$ git clone https://github.com/DiegoCaballeroRuiz/yabs
$ cd yabs
$ yabs build --release
```

## Known issues
- `yabs` does not clean up object files that it no longer needs, it is recommended to run this as the build command:
```bash
$ yabs clean --build-dir build && yabs build
```
- `yabs` does not currently use the C/C++ version other than to use a C or C++ compiler.
