#ifndef GTA6_PS1_CHARACTERS_H
#define GTA6_PS1_CHARACTERS_H

#include <stdint.h>

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t half_width;
    int16_t half_height;
    int16_t half_depth;
    uint8_t palette;
} CharacterPart;

typedef struct {
    const char *name;
    const CharacterPart *parts;
    uint8_t part_count;
} CharacterModel;

extern const CharacterModel gta6_player_model;
extern const CharacterModel gta6_second_lead_model;

#endif
