/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <stdbool.h>
#include <stdio.h>

bool save_map(const char *path, wolf_map_t *map)
{
    FILE *f = fopen(path, "wb");

    if (!f)
        return false;
    fwrite(&map->len_x, sizeof(int), 1, f);
    fwrite(&map->len_y, sizeof(int), 1, f);
    for (int i = 0; i < map->len_y; i++) {
        fwrite(map->map[i], sizeof(map_el_t), map->len_x, f);
    }
    fclose(f);
    return true;
}
