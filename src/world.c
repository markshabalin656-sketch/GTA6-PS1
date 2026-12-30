/*
 * GTA6-PS1 world blockout data.
 * Original low-poly layout inspired by the uploaded island-map reference.
 * Coordinates are prototype world units; this is not a ripped GTA map.
 */
#include "world.h"

const District gta6_districts[] = {
    {"Pine Ridge",       0,   900, ZONE_FOREST},
    {"North Shore",      0,   620, ZONE_BEACH},
    {"West Bay",       -760,  120, ZONE_SUBURB},
    {"Port Azure",      760,  180, ZONE_INDUSTRIAL},
    {"Vice Center",       0, -180, ZONE_DOWNTOWN},
    {"South Beach",      80, -720, ZONE_BEACH},
    {"Suncoast Airport",-120,-1120, ZONE_AIRPORT},
    {"Keys Highway",    220, -930, ZONE_HIGHWAY}
};
const unsigned int gta6_district_count =
    sizeof(gta6_districts) / sizeof(gta6_districts[0]);

/* Large land masses / gameplay sectors. */
const WorldBlock gta6_world_blocks[] = {
    {-520,  760, 760, 520, ZONE_FOREST},
    {  40,  780, 620, 420, ZONE_FOREST},
    {-760,  120, 420, 500, ZONE_SUBURB},
    {-280,  120, 520, 500, ZONE_SUBURB},
    { 260,  120, 500, 560, ZONE_SUBURB},
    { 760,  120, 360, 520, ZONE_INDUSTRIAL},
    {-420, -320, 700, 520, ZONE_SUBURB},
    { 260, -280, 620, 600, ZONE_DOWNTOWN},
    {-120, -760, 760, 420, ZONE_BEACH},
    { 240, -1040, 420, 260, ZONE_AIRPORT},
    { 720, -720, 260, 420, ZONE_BEACH},
    {-900, -520, 220, 360, ZONE_BEACH}
};
const unsigned int gta6_world_block_count =
    sizeof(gta6_world_blocks) / sizeof(gta6_world_blocks[0]);

/* First city blockout: varied low-rise and skyline silhouettes. */
const BuildingBlock gta6_buildings[] = {
    {-160, -80,  90,  90, 120, 0},
    { -40, -80,  70,  70, 220, 1},
    {  70, -80,  90,  90, 160, 2},
    { 190, -80,  80,  80, 280, 1},
    { 310, -80,  90,  90, 190, 3},
    {-160,-210, 100,  80, 100, 2},
    { -20,-210,  80,  80, 170, 3},
    { 100,-210, 100,  90, 240, 1},
    { 240,-210,  90,  90, 130, 0},
    { 370,-210, 100,  80, 200, 2},
    {-180,-350, 110,  90,  90, 3},
    { -30,-350,  90,  90, 150, 0},
    { 100,-350,  80,  90, 210, 2},
    { 220,-350, 110,  90, 110, 1},
    { 370,-350,  90,  90, 180, 3}
};
const unsigned int gta6_building_count =
    sizeof(gta6_buildings) / sizeof(gta6_buildings[0]);
