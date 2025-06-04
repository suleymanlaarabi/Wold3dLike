/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System.h>

static int is_within_bounds(wolf_map_t *map, sfVector2i pos, sfVector2i size)
{
    if (pos.x <= 1 || pos.y <= 1)
        return 0;
    if (pos.x + size.x >= map->len_x - 1 || pos.y + size.y >= map->len_y - 1)
        return 0;
    return 1;
}

static int is_area_empty(wolf_map_t *map, sfVector2i pos, sfVector2i size)
{
    int i;
    int j;

    for (int k = 0; k <= (size.x + 2) * (size.y + 2) - 1; k++) {
        i = pos.x - 1 + k / (size.y + 2);
        j = pos.y - 1 + k % (size.y + 2);
        if (map->map[i][j].type != NONE)
            return 0;
    }
    return 1;
}

int can_place_house(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size
)
{
    if (!is_within_bounds(map, pos, size))
        return 0;
    if (!is_area_empty(map, pos, size))
        return 0;
    return 1;
}
