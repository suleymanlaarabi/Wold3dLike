/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

void fill_map_border(wolf_map_t *map)
{
    uint len_x = map->len_x;
    uint len_y = map->len_y;

    for (uint x = 0; x < len_x; x++) {
        if (map->map[x][0].type == NONE)
            map->map[x][0].type = BRICK_WALL;
        if (map->map[x][len_y - 1].type == NONE)
            map->map[x][len_y - 1].type = BRICK_WALL;
    }
    for (uint y = 0; y < len_y; y++) {
        if (map->map[0][y].type == NONE)
            map->map[0][y].type = BRICK_WALL;
        if (map->map[len_x - 1][y].type == NONE)
            map->map[len_x - 1][y].type = BRICK_WALL;
    }
}
