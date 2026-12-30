# GTA6-PS1 — island map and character plan

## Map blockout from the uploaded reference

The screenshot is used only as a broad composition guide. The game uses an original low-poly island layout rather than copied map artwork.

- **North / Pine Ridge:** green hills, forest roads, small lakes and scattered houses.
- **West Bay:** coastal suburbs, marina, beaches and a bridge toward the central island.
- **Vice Center:** dense downtown grid, taller skyline, wide roads and intersections.
- **Port Azure:** docks, warehouses, container yards and industrial roads.
- **South Beach:** long coastline, hotels, palm-lined streets and small offshore islands.
- **Suncoast Airport:** runway, terminal apron, hangars and highway connection.
- **Keys Highway:** causeway bridges and island-to-island driving.

World coordinates and district/building blockout data are in `src/world.c`. They are prototype coordinates, not a traced copy of the screenshot.

## Playable scene sequence

1. **Opening:** a low-poly coastal road at sunset; camera follows the player from behind.
2. **Downtown arrival:** traffic, pedestrians, storefronts and a skyline vista.
3. **Port mission hub:** warehouses, parked vehicles and a short on-foot objective.
4. **Beach drive:** palms, ocean edge, road barriers and bridges.
5. **Airport approach:** terminal, runway lights and service roads.

## Original PS1-era character direction

- **Player character:** adult streetwise protagonist, short dark hair, light jacket, jeans and chunky low-poly shoes. Third-person camera stays behind the character.
- **Second lead:** adult woman protagonist, dark tied-back hair, red/cream streetwear and compact low-poly silhouette. She is a separate selectable/story character in a later milestone.
- **Pedestrians:** small palette-swapped low-poly civilians with simple walk cycles.
- **Police NPCs:** original uniform silhouettes; basic patrol/chase state planned later.

No GTA VI meshes, textures, animations, audio or executable code are included. Character names, models and textures will be original.

## Build status

This commit adds world layout data and the scene/character specification. The existing executable still displays the earlier graphics placeholder; the new world data is not yet rendered. A PSn00bSDK build and emulator/hardware test are still required.
