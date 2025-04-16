/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include "entity_kit.h"
#include <string.h>

void game(engine_t *engine, scene_t *new)
{
    entity_t *map_xyentity = create_entity(my_vec_emplace(&new->entities), NULL);
    create_player_entity(engine, new);
    create_player_view_entity(engine, new);
    wolf_map_t map = {
        .len_x = 16,
        .len_y = 16,
        .map = malloc(sizeof(int *) * map.len_y)
    };
    static int map_data[16][16] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,1,1,1,1,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,1,1,1,1,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0}
    };
    for (int i = 0; i < map.len_y; i++) {
        map.map[i] = map_data[i];
    }
    wolf_map_t *allocated_map = malloc(sizeof(wolf_map_t));
    memcpy(allocated_map, &map, sizeof(wolf_map_t));

    map_xyentity->data = allocated_map;

    map_entity(engine, map_xyentity, "map");

    map_xyentity->free_func = (void *) free_wolf_map;
}
