/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

void horizontal_path(wolf_map_t *map, int row)
{
    int size = map->len_x;

    for (int x = 1; x < size - 1; x++) {
        if (map->map[x][row].type == BRICK_WALL)
            map->map[x][row].type = (rand() % 5 == 0) ? DOOR : NONE;
        else
            map->map[x][row].type = NONE;
    }
}

void vertical_path(wolf_map_t *map, int col)
{
    int size = map->len_x;

    for (int y = 1; y < size - 1; y++) {
        if (map->map[col][y].type == BRICK_WALL)
            map->map[col][y].type = (rand() % 5 == 0) ? DOOR : NONE;
        else
            map->map[col][y].type = NONE;
    }
}

void create_paths(wolf_map_t *map)
{
    int size = map->len_x;
    int row;
    int col;

    for (int i = 0; i < 2 + size / 20; i++) {
        row = 5 + rand() % (size - 10);
        col = 5 + rand() % (size - 10);
        horizontal_path(map, row);
        vertical_path(map, col);
    }
}
