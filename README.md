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

**Milestone 2 — playable 3D scene prototype**
- GTE-transformed low-poly boxes are used for buildings, road blocks, vehicles and pedestrians.
- A third-person follow camera tracks the player.
- Digital controller input supports turning, forward/back movement and strafing.
- The player is represented by an original block-built character.

**Still incomplete:** the island district data is not yet streamed/rendered as a full map; the current scene is a small hand-built coastal test area. Character animation, collisions, vehicle driving, missions and audio remain future work.

## Build
Install PSn00bSDK and its supported MIPS toolchain/CMake environment, then configure and build this project using the SDK's documented workflow. The CMake project expects the PSn00bSDK CMake package to be available.

The output CD image target is `iso`; the SDK generates the .bin and .cue files in the build directory. A build has not yet been verified in this environment.

## Controller
- D-pad Up/Down: move forward/back
- D-pad Left/Right: turn
- Square/Circle: strafe left/right
- Cross: enter or leave the nearby red car; while driving, D-pad controls the car

## Project structure
- `src/main.c` — GTE scene, controller input, third-person camera and basic car mode
- `src/world.h`, `src/world.c` — island districts and city blockout data
- `docs/MIAMI_MAP_BLOCKOUT.md` — scene plan and original character concepts
- `CMakeLists.txt` — PSn00bSDK build target and CD image
- `iso.xml`, `system.cnf` — disc boot configuration

## License
Project code: MIT. PSn00bSDK is a separate project under its own license.
