# GTA6-PS1 — retro open-world prototype

An original PlayStation 1 homebrew game prototype inspired by the style of early 3D open-world games. This is an independent project and does not include Rockstar code, assets, maps, music, or trademarks.

## Target
- Original PlayStation (homebrew bootable CD image)
- PS1 emulators
- C + PSn00bSDK + CMake

## Current milestone
**Milestone 0 — bootable graphics foundation**
- 320x240 double-buffered display
- PSn00bSDK GPU setup
- Retro city-street placeholder scene and player marker
- BIN/CUE generation through the SDK CD-image helper

This is an early foundation, not a complete GTA-scale game yet. Character animation, real 3D world geometry, vehicles, missions, audio and save support are planned milestones.

## Build
Install PSn00bSDK and its supported MIPS toolchain/CMake environment, then configure and build this project using the SDK's documented workflow. The CMake project expects the PSn00bSDK CMake package to be available.

The output CD image target is iso; the SDK generates the .bin and .cue files in the build directory.

## Controls
Controller support is the next milestone. The current prototype is a graphics/boot test.

## Project structure
- src/main.c — graphics initialization and prototype scene
- CMakeLists.txt — PSn00bSDK build target and CD image
- iso.xml — disc layout
- system.cnf — PS1 boot configuration

## License
Project code: MIT. PSn00bSDK is a separate project under its own license.
