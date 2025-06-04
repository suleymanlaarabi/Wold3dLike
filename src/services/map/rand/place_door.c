/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"

void set_door_on_cell(
    wolf_map_t *map,
    uint i,
    uint j,
    int *door_placed
)
{
    if (map->map[i][j].type == BRICK_WALL) {
        map->map[i][j].type = DOOR;
        *door_placed = 1;
    }
}

void set_door_at_brick(
    wolf_map_t *map,
    uint size,
    int *door_placed
)
{
    for (uint i = 1; i < size - 1 && !(*door_placed); i++) {
        for (uint j = 1; j < size - 1 && !(*door_placed); j++) {
            set_door_on_cell(map, i, j, door_placed);
        }
    }
}

void set_random_door(
    wolf_map_t *map,
    uint size
)
{
    uint pos = 1 + rand() % (size - 2);

    map->map[pos][0].type = DOOR;
}

void place_door_rand(wolf_map_t *map, uint size)
{
    int door_placed = 0;

    if (size <= 4)
        return;
    set_door_at_brick(map, size, &door_placed);
    if (!door_placed) {
        set_random_door(map, size);
    }
}
