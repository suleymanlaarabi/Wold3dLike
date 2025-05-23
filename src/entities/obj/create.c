/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "hashtable.h"
#include "obj.h"
#include "player.h"
#include "vec.h"
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <stdio.h>

wolf_obj_t *create_obj(
    engine_t *engine,
    wolf_obj_t *obj,
    char *texture_key
)
{
    sfTexture *texture = GET(engine->asset_server.textures, texture_key);
    sfSprite *spr = sfSprite_create();

    *obj = (wolf_obj_t) {0};
    sfSprite_setTexture(spr, texture, sfTrue);
    obj->spr = spr;
    obj->scale = 1;
    return obj;
}

wolf_obj_t *obj_from_sprite_player(
    engine_t *engine,
    char *texture,
    sfVector2f pos,
    obj_update_t interaction
)
{
    sfSprite *spr = sfSprite_create();
    player_t *player = fetch_player(engine);
    wolf_obj_t *obj = my_vec_emplace(&player->objs);

    sfSprite_setTexture(spr,
        GET(engine->asset_server.textures, texture), sfTrue);
    *obj = (wolf_obj_t) {
        .pos = pos,
        .entity = -1,
        .spr = spr,
        .scale = 3,
        .y = 0,
        .interaction_func = interaction
    };
    return obj;
}
