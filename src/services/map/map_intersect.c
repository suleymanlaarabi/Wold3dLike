/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <stdbool.h>
#include "map.h"

bool is_wall(wolf_map_t *map, int x, int y)
{
    if (x < 0 || x >=  map->len_x || y < 0 || y >= map->len_y)
        return true;
    return map->map[y][x] != 0;
}
