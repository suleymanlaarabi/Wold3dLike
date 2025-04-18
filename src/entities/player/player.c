/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory_update.h"
#include "factory_entity_data.h"
#include "map.h"
#include <math.h>
#include <stdlib.h>

static void update_player(
    engine_t *engine,
    entity_t *entity
)
{
    player_t *player = entity->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    update_player_position(map, player);
    update_player_angle(player);
    draw_floor_and_ceiling(engine->window);
    cast_all_rays(map, engine->window, player);
}

static player_t *init_player(void)
{
    player_t *player = malloc(sizeof(player_t));

    player->x = 6 * TILE_SIZE;
    player->y = 6 * TILE_SIZE;
    player->angle = M_PI / 2;
    return player;
}

entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_entity_data(init_player()),
        factory_update(update_player)
    );

    entity->free_func = free;
    return entity;
}
