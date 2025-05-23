/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System/Vector2.h>

void set_wall_or_door(wolf_map_t *map, int ni, int nj)
{
    if (rand() % 10 == 0) {
        map->map[ni][nj].type = DOOR;
    } else {
        map->map[ni][nj].type = BRICK_WALL;
    }
}

int is_valid_position(int ni, int nj, uint size)
{
    return (ni > 0 && ni < (int)size - 1 && nj > 0 && nj < (int)size - 1);
}

void try_extend_wall(
    wolf_map_t *map,
    uint size,
    sfVector2i pos,
    sfVector2i dir
)
{
    int ni;
    int nj;

    if (rand() % 3 == 0) {
        ni = pos.x + dir.x;
        nj = pos.y + dir.y;
        if (is_valid_position(ni, nj, size)) {
            set_wall_or_door(map, ni, nj);
        }
    }
}

void add_wall_extensions(wolf_map_t *map, uint size, uint i, uint j)
{
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

    for (int d = 0; d < 4; d++) {
        try_extend_wall(
            map, size,
            VECI(i, j),
            VECI(directions[d][0], directions[d][1])
        );
    }
}
