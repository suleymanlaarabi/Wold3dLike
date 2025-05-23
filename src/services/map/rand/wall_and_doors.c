/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

void process_wall_cell(wolf_map_t *map, uint size, uint i, uint j)
{
    if (rand() % 5 < 2) {
        map->map[i][j].type = BRICK_WALL;
        add_wall_extensions(map, size, i, j);
    }
}

void generate_walls_and_doors(wolf_map_t *map, uint size)
{
    for (uint i = 2; i < size - 1; i += 2) {
        for (uint j = 2; j < size - 1; j += 2) {
            process_wall_cell(map, size, i, j);
        }
    }
}
