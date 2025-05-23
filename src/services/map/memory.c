/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <stdlib.h>
#include <string.h>
#include "map.h"

wolf_map_t *alloc_map(uint size, const char *name)
{
    wolf_map_t *new_map = malloc(sizeof(wolf_map_t));

    new_map->name = strdup(name);
    new_map->len_x = size;
    new_map->len_y = size;
    new_map->map = malloc(size * sizeof(map_el_t *));
    for (uint i = 0; i < size; i++)
        new_map->map[i] = calloc(size * sizeof(map_el_t), 1);
    fill_map_border(new_map);
    return new_map;
}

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
