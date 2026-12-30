# Monopoly-style PS1 board game

A new, separate PS1 project area. The existing GTA6-PS1 prototype is left untouched.

## Target
- PlayStation 1 executable built with PSn00bSDK (CMake).
- 320x240 double-buffered display, low-poly 3D board and dice.
- Square board with 40 spaces arranged around its perimeter.
- One human player and one CPU opponent in the first playable milestone.
- Controller navigation, roll, movement animation, buy/pass decision, rent and turn changes.

## Board model
The board uses original fictional street names and an original visual layout while following familiar property-trading board-game rules:
- 22 purchasable streets in eight colour groups.
- Four rail stations and two utility spaces.
- Start, jail/visiting, free parking, go-to-jail, chance and community event spaces.
- Houses and hotels after a player owns a complete colour group.

## Pieces
Initial selectable tokens: horse, penguin and ship. Tokens are original low-poly models.

## Milestones
1. Bootable PS1 program, title menu and 3D square board.
2. Dice roll (1-6), token movement and turn state.
3. Buying properties, rent and CPU opponent.
4. Event cards, jail, houses/hotels and bankruptcy.
5. Save/load and final BIN/CUE build verification.

## Build
This folder is intended to be configured as its own PSn00bSDK CMake project. Do not treat the source archive as a playable disc image. A successful compiler run and emulator test are required before claiming a working BIN/CUE.

## Controls (planned)
D-pad: menu and choices. Cross: confirm / roll. Circle: cancel / end prompt.
