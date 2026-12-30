#ifndef GTA6_PS1_WORLD_H
#define GTA6_PS1_WORLD_H

#include <stdint.h>

typedef enum {
    ZONE_OCEAN = 0,
    ZONE_BEACH,
    ZONE_FOREST,
    ZONE_SUBURB,
    ZONE_DOWNTOWN,
    ZONE_INDUSTRIAL,
    ZONE_AIRPORT,
    ZONE_HIGHWAY
} ZoneType;

typedef struct {
    int16_t x;
    int16_t z;
    int16_t width;
    int16_t depth;
    uint8_t type;
} WorldBlock;

typedef struct {
    int16_t x;
    int16_t z;
    int16_t width;
    int16_t depth;
    int16_t height;
    uint8_t color;
} BuildingBlock;

typedef struct {
    const char *name;
    int16_t x;
    int16_t z;
    uint8_t type;
} District;

extern const District gta6_districts[];
extern const unsigned int gta6_district_count;
extern const WorldBlock gta6_world_blocks[];
extern const unsigned int gta6_world_block_count;
extern const BuildingBlock gta6_buildings[];
extern const unsigned int gta6_building_count;

#endif
