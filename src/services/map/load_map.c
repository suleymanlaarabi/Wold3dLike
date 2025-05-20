/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include <SFML/System.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

wolf_map_t *default_map(void)
{
    wolf_map_t *map = malloc(sizeof(wolf_map_t));

    map->len_x = 8;
    map->len_y = 8;
    map->map = malloc(sizeof(int *) * map->len_y);
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = malloc(sizeof(int) * map->len_x);
        for (int x = 0; x < map->len_x; x++) {
            map->map[i][x].type = NONE;
        }
    }
    map->name = NULL;
    fill_map_border(map);
    return map;
}

static wolf_map_t *handle_error(FILE *f, wolf_map_t *map)
{
    if (f)
        fclose(f);
    if (map)
        free(map);
    return default_map();
}

wolf_map_t *read_map(const char *filename)
{
    FILE *file = fopen(filename, "r");
    wolf_map_t *map = malloc(sizeof(wolf_map_t));

    *map = (wolf_map_t) {0};
    if (!file)
        return handle_error(file, map);
    map->name = NULL;
    if (fread(&map->len_x, sizeof(int), 1, file) < sizeof(int) ||
        fread(&map->len_y, sizeof(int), 1, file) < sizeof(int))
        return handle_error(file, map);
    map->map = malloc(sizeof(int *) * map->len_y);
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = malloc(sizeof(int) * map->len_x);
        fread(map->map[i], sizeof(int), map->len_x, file);
    }
    fclose(file);
    return map;
}
