#ifndef MAPS_H
#define MAPS_H

#include <gb/gb.h>

#define MAP_W 20
#define MAP_H 18

extern const unsigned char level_map[MAP_H * MAP_W];

UINT8 is_solid(UINT8 tile);

#endif
