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

    map_xyentity->data = read_map("./map.wtf");
    map_entity(engine, map_xyentity, "map");
    map_xyentity->free_func = (void *) free_wolf_map;
}
