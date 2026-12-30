# GTA6-PS1 — retro open-world prototype

An original PlayStation 1 homebrew game prototype inspired by the style of early 3D open-world games. This independent project uses original code and planned original assets; it does not include Rockstar game files.

## Target
- Original PlayStation homebrew CD image
- PS1 emulators
- C + PSn00bSDK + CMake

## Current milestone
**Milestone 1 — island-world blockout data**
- Uploaded island-map screenshot used as broad composition reference
- Original districts: Pine Ridge, West Bay, Vice Center, Port Azure, South Beach and Suncoast Airport
- Prototype terrain sectors and downtown building coordinates in `src/world.c`
- Scene sequence and original PS1 character direction in `docs/MIAMI_MAP_BLOCKOUT.md`

**Important:** the new world data is currently a data foundation and is not yet drawn by the game renderer. The executable still shows the earlier milestone 0 graphics placeholder. Character meshes, third-person camera, controller movement, traffic and missions remain to be implemented.

## Build
Install PSn00bSDK and its supported MIPS toolchain/CMake environment, then configure and build this project using the SDK's documented workflow. The CMake project expects the PSn00bSDK CMake package to be available.

The output CD image target is `iso`; the SDK generates the .bin and .cue files in the build directory. A build has not yet been verified in this environment.

## Project structure
- `src/main.c` — current graphics placeholder
- `src/world.h`, `src/world.c` — island districts and city blockout data
- `docs/MIAMI_MAP_BLOCKOUT.md` — scene plan and original character concepts
- `CMakeLists.txt` — PSn00bSDK build target and CD image
- `iso.xml`, `system.cnf` — disc boot configuration

## License
Project code: MIT. PSn00bSDK is a separate project under its own license.
