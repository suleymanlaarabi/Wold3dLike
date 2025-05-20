/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <stdlib.h>
#include "map.h"

void clear_wolf_map(wolf_map_t *map)
{
    for (int y = 0; y < map->len_y; y++) {
        free(map->map[y]);
    }
    free(map->map);
}

void free_wolf_map(wolf_map_t *map)
{
    for (int y = 0; y < map->len_y; y++) {
        free(map->map[y]);
    }
    free(map->map);
    free(map);
}
