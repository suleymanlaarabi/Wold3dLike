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
#include "renderer.h"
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
    float top = sfKeyboard_isKeyPressed(sfKeyLControl) ? 100. : 0;

    update_player_position(map, player, engine->delta_time);
    update_player_angle(engine, player);
    player->renderer.wall_renderer.top = player->renderer.camera.angle_y + top;
    draw_floor_and_ceiling(&player->renderer.wall_renderer);
    cast_player_rays(map, player);
}

void init_world_renderer(
    world_renderer_t *renderer,
    engine_t *engine
)
{
    init_wall_renderer(engine, &renderer->wall_renderer);
}

static player_t *init_player(engine_t *engine)
{
    player_t *player = malloc(sizeof(player_t));

    init_world_renderer(&player->renderer, engine);
    player->inventory = (player_inventory_t) {.ammo = 0, .life = 3};
    player->renderer.camera.pos.x = 1.3 * TILE_SIZE;
    player->renderer.camera.pos.y = 1.3 * TILE_SIZE;
    player->renderer.camera.angle = M_PI / 2;
    return player;
}

static void free_player(player_t *player)
{
    sfSprite_destroy(player->renderer.wall_renderer.spr);
    sfRectangleShape_destroy(player->renderer.wall_renderer.wall);
    free(player);
}

entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_entity_data(init_player(engine)),
        factory_update(update_player),
        factory_map("player")
    );

    entity->free_func = (void *) free_player;
    map_entity(engine, entity, "player");
    return entity;
}
