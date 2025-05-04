/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "player.h"
#include "entity_kit.h"
#include "factory_update.h"
#include "factory_map.h"
#include "factory_entity_data.h"
#include "map.h"
#include "raycast.h"
#include <SFML/Graphics.h>
#include <math.h>
#include <stdlib.h>

static void update_player(
    engine_t *engine,
    entity_t *entity
)
{
    player_t *player = entity->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    player->renderer.top = sfKeyboard_isKeyPressed(sfKeyLControl) ? 100. : 0;
    update_player_position(map, player, engine->delta_time);
    update_player_angle(player, engine->delta_time);
    draw_floor_and_ceiling(&player->renderer);
    cast_player_rays(map, player);
}

static player_t *init_player(sfRenderWindow *window)
{
    player_t *player = malloc(sizeof(player_t));

    init_wall_renderer(&player->renderer, window);
    player->pos.x = 1.1 * TILE_SIZE;
    player->pos.y = 1.1 * TILE_SIZE;
    player->angle = M_PI / 2;
    return player;
}

static void free_player(player_t *player)
{
    sfRectangleShape_destroy(player->renderer.wall);
    free(player);
}

entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_entity_data(init_player(engine->window)),
        factory_update(update_player),
        factory_map("player")
    );

    entity->free_func = (void *) free_player;
    map_entity(engine, entity, "player");
    return entity;
}
