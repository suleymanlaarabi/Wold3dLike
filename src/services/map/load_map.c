/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

wolf_map_t *read_map(const char *filename)
{
    FILE *file = fopen(filename, "r");
    wolf_map_t *map = malloc(sizeof(wolf_map_t));

    if (!file) {
        return NULL;
    }
    map->name = strdup(filename);
    fread(&map->len_x, sizeof(int), 1, file);
    fread(&map->len_y, sizeof(int), 1, file);
    map->map = malloc(sizeof(int *) * map->len_y);
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = malloc(sizeof(int) * map->len_x);
        fread(map->map[i], sizeof(int), map->len_x, file);
    }
    fclose(file);
    return map;
}
