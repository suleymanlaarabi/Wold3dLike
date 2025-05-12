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
    return map->map[y][x].type == BRICK_WALL;
}
