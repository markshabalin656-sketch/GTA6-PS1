/*
 * Original low-poly character blockout parts for GTA6-PS1.
 * Each part is a box primitive in local character coordinates.
 * Palette IDs are resolved by the renderer in a later milestone.
 */
#include "characters.h"

/* Adult protagonist: jacket, head, arms, trousers and boots. */
static const CharacterPart player_parts[] = {
    {  0,  82,  0, 18, 27, 10, 1}, /* torso */
    {  0, 126,  0, 11, 13, 10, 2}, /* head */
    {-25,  82,  0,  7, 25,  7, 1}, /* left arm */
    { 25,  82,  0,  7, 25,  7, 1}, /* right arm */
    {-10,  35,  0,  8, 24,  9, 3}, /* left leg */
    { 10,  35,  0,  8, 24,  9, 3}, /* right leg */
    {-10,   8,  3,  9,  6, 13, 4}, /* left boot */
    { 10,   8,  3,  9,  6, 13, 4}  /* right boot */
};

/* Second adult lead: distinct jacket palette and silhouette. */
static const CharacterPart second_lead_parts[] = {
    {  0,  82,  0, 16, 26, 10, 5}, /* torso */
    {  0, 126,  0, 10, 13, 10, 6}, /* head */
    {-22,  82,  0,  6, 24,  7, 5}, /* left arm */
    { 22,  82,  0,  6, 24,  7, 5}, /* right arm */
    {-9,   35,  0,  7, 24,  8, 3}, /* left leg */
    { 9,   35,  0,  7, 24,  8, 3}, /* right leg */
    {-9,    8,  3,  8,  6, 12, 4}, /* left boot */
    { 9,    8,  3,  8,  6, 12, 4}  /* right boot */
};

const CharacterModel gta6_player_model = {
    "Player prototype", player_parts,
    (uint8_t)(sizeof(player_parts) / sizeof(player_parts[0]))
};

const CharacterModel gta6_second_lead_model = {
    "Second lead prototype", second_lead_parts,
    (uint8_t)(sizeof(second_lead_parts) / sizeof(second_lead_parts[0]))
};
