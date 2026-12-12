# Setup
Being able to call `yabs init .` and have it do the following:
- Initialize a git repo with `main` as the current branch
- Create a `.gitignore` file that ignores the data that yabs generates automatically:
    - `[Bb]uild/` and `[Bb]in/` directories
    - `[Dd]ependencies/` directory
    - `.clangd` file
    - ...
- Create the `yabs.lua`/`build.lua` file with default content.

# Build profiles
Being able to call `yabs (debug)` or `yabs release` without having to configure the profiles separately. The final executable has different propierties depending on the profile:
|                   | In debug  | In release  |
| ----------------- | --------- | ----------- |
| **Optimizations** | None      | O3          |
| **Debug info**    | Yes       | No          |
| **Output dir**    | bin/debug | bin/release |


# Task system
Needs a lot of thought still, but making dependency management asynchronous and customizable would be the goal, for that approach it would be cool to have a "*task*" system, allowing to create tasks and wait for them. Roguh idea:
```lua
local task = yabs.create_task {
    name = "raylib"
    src = yabs.GITHUB .. "raysan5/raylib"
    type = "staticlib"
}

local another_task = yabs.create_task {
    ...
}

yabs.tasks_wait{task, another_task}
```
