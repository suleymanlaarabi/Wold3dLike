/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <stdlib.h>

void place_door(wolf_map_t *map, uint size)
{
    int door_side = rand() % 4;
    int door_pos = 1 + rand() % (size - 2);

    switch (door_side) {
        case 0:
            map->map[door_pos][0].type = DOOR;
            break;
        case 1:
            map->map[size - 1][door_pos].type = DOOR;
            break;
        case 2:
            map->map[door_pos][size - 1].type = DOOR;
            break;
        case 3:
            map->map[0][door_pos].type = DOOR;
            break;
    }
}

wolf_map_t *generate_map(uint size)
{
    wolf_map_t *new_map = alloc_map(size, "Generated Map");

    generate_houses(new_map);
    create_paths(new_map);
    place_door(new_map, size);
    return new_map;
}
