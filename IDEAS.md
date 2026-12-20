# Setup
Being able to call `yabs init <dir>` or `yabs new <dirname>` and have it do the following:
- Initialize a git repo with `main` as the current branch
- Create a `.gitignore` file that ignores the data that yabs generates automatically:
    - `[Bb]uild/` and `[Bb]in/` directories
    - `[Dd]ependencies/` directory
    - `.clangd` file
    - ...
- Create the `yabs.lua`/`build.lua` file with default content.

# Build profiles
Being able to call `yabs build (--debug)` or `yabs build --release` without having to configure the profiles separately. The final executable has different propierties depending on the profile:
|                   | In debug     | In release  |
| ----------------- | ------------ | ----------- |
| **Optimizations** | None         | O3          |
| **Debug info**    | Yes          | No          |
| **Output dir**    | target/debug | target/release |


# Task system
Please look at `./examples/tasks.lua`
