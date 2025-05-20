/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "player.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_map.h"
#include "factory_entity_data.h"
#include "map.h"
#include "obj.h"
#include "renderer.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Window/Joystick.h>
#include <math.h>
#include "vec.h"
#include <stdio.h>
#include <stdlib.h>

static void update_player(
    engine_t *engine,
    entity_t *entity
)
{
    player_t *player = entity->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;
    float top = sfKeyboard_isKeyPressed(sfKeyLControl) ? 100. : 0;

    update_player_position(map, player, engine);
    update_player_angle(engine, player);
    player->dir.x = cosf(player->renderer.camera.angle);
    player->dir.y = sinf(player->renderer.camera.angle);
    player->renderer.wall_renderer.top = player->renderer.camera.angle_y + top;
    draw_floor_and_ceiling(&player->renderer.wall_renderer);
    cast_player_rays(engine, map, player);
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
    player->inventory = (player_inventory_t) {
        .ammo = 0, .life = 3, .light = 13.f, .light_enabled = 0
    };
    player->renderer.camera.pos.x = 1.3 * TILE_SIZE;
    player->renderer.camera.pos.y = 1.3 * TILE_SIZE;
    player->renderer.camera.angle = M_PI / 2;
    player->renderer.camera.angle_y = 0;
    my_vec_init(&player->objs, sizeof(wolf_obj_t), 30);
    return player;
}

static void free_player(player_t *player)
{
    sfSprite_destroy(player->renderer.wall_renderer.spr);
    sfRectangleShape_destroy(player->renderer.wall_renderer.wall);
    free(player);
}

static void toggle_flash_light(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;

    player->inventory.light_enabled = !player->inventory.light_enabled;
}

static void increase_flash_light(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;

    player->inventory.light -= 1.f;
    if (player->inventory.light <= 0.f) {
        player->inventory.light = 13.f;
    }
}

entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
)
{
    sfTexture *texture = GET_TEXTURE(engine, heart);
    entity_t *entity = FACTORY(engine, scene,
        factory_entity_data(init_player(engine)),
        factory_update(update_player),
        factory_map("player")
    );
    sfSprite *sprite = sfSprite_create();
    wolf_obj_t *obj = my_vec_emplace(get_player_objs(entity->data));

    create_obj(engine, obj, "heart");
    obj->pos = VECF(300, 150);
    obj->entity = FACTORY(engine, scene, factory_entity_data(obj));
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setScale(sprite, VECF_SPLAT(7));
    add_event(scene, sfKeyF, toggle_flash_light, NULL);
    add_event(scene, sfKeyH, increase_flash_light, NULL);
    PUSH_OBJS(entity->data,
        OBJR(VECF(300, 150), sprite), OBJR(VECF(500, 300), sprite));
    entity->free_func = (void *) free_player;
    return entity;
}
