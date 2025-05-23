/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include <SFML/System/Vector2.h>

static void set_wall_if_on_border(
    wolf_map_t *map,
    sfVector2i idx,
    sfVector2i pos,
    sfVector2i size
)
{
    if (idx.x == pos.x ||
        idx.x == pos.x + size.x - 1 ||
        idx.y == pos.y ||
        idx.y == pos.y + size.y - 1)
        map->map[idx.x][idx.y].type = BRICK_WALL;
}

static void place_horizontal_walls(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size,
    int i
)
{
    for (int j = pos.y; j < pos.y + size.y; j++) {
        set_wall_if_on_border(map, VECI(i, j), pos, size);
    }
}

void place_outer_walls(wolf_map_t *map, sfVector2i pos, sfVector2i size)
{
    for (int i = pos.x; i < pos.x + size.x; i++) {
        place_horizontal_walls(map, pos, size, i);
    }
}

void place_door_on_wall(wolf_map_t *map, sfVector2i pos, sfVector2i size)
{
    int door_wall = rand() % 4;
    int door_pos;

    if (door_wall == 0) {
        door_pos = pos.x + 1 + rand() % (size.x - 2);
        map->map[door_pos][pos.y].type = DOOR;
    }
    if (door_wall == 1) {
        door_pos = pos.y + 1 + rand() % (size.y - 2);
        map->map[pos.x + size.x - 1][door_pos].type = DOOR;
    }
    if (door_wall == 2) {
        door_pos = pos.x + 1 + rand() % (size.x - 2);
        map->map[door_pos][pos.y + size.y - 1].type = DOOR;
    }
    if (door_wall == 3) {
        door_pos = pos.y + 1 + rand() % (size.y - 2);
        map->map[pos.x][door_pos].type = DOOR;
    }
}

void place_inner_wall_with_door(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size
)
{
    int wall_pos = pos.x + 2 + rand() % (size.x - 4);
    int door_pos;

    for (int j = pos.y + 1; j < pos.y + size.y - 1; j++)
        map->map[wall_pos][j].type = BRICK_WALL;
    door_pos = pos.y + 1 + rand() % (size.y - 2);
    map->map[wall_pos][door_pos].type = DOOR;
}

void place_house(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size
)
{
    place_outer_walls(map, pos, size);
    place_door_on_wall(map, pos, size);
    if (size.x > 4 && size.y > 4 && rand() % 3 == 0) {
        place_inner_wall_with_door(map, pos, size);
    }
}
