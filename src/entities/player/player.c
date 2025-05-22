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
    cast_player_rays(engine, map, player);
}

static void free_player(player_t *player)
{
    wolf_obj_t *array = player->objs.data;

    for (uint i = 0; i < player->objs.length; i++) {
        sfSprite_destroy(array[i].spr);
    }
    my_vec_free(&player->objs);
    my_vec_free(&player->players);
    my_vec_free(&player->inventory.guns);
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

    add_event(scene, sfKeyF, toggle_flash_light, NULL);
    add_event(scene, sfKeyH, increase_flash_light, NULL);
    entity->free_func = (void *) free_player;
    online_managers(engine, scene);
    return entity;
}
