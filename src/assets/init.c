/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include <stdio.h>
#include "map.h"
#include "player.h"
#include "vec.h"
#include "engine.h"

static sfSprite *sprite_from_texture(sfTexture *texture)
{
    sfSprite *spr = sfSprite_create();

    sfSprite_setTexture(spr, texture, sfTrue);
    return spr;
}

static void free_spr(my_vec_t *vec)
{
    sfSprite **array = vec->data;

    for (uint i = 0; i < vec->length; i++) {
        sfSprite_destroy(array[i]);
    }
    my_vec_free_allocated(vec);
}

static void insert_states(
    engine_t *engine
)
{
    FILE *f = fopen("state.conf", "rb");
    player_state_t state = {0};

    if (f) {
        fread(&state, sizeof(player_state_t), 1, f);
        fclose(f);
    }
    push_asset(&engine->asset_server, "state", ALLOC_STRUCT(state), free);
}

void insert_asset(engine_t *engine)
{
    my_vec_t *map_textures = new_vec(sizeof(sfSprite *), MAP_EL_LEN);
    sfSprite *brick = sprite_from_texture(GET_TEXTURE(engine, brick));
    sfSprite *door = sprite_from_texture(GET_TEXTURE(engine, door));
    sfSprite *player_spawner = sprite_from_texture(GET_TEXTURE(engine, player_spawner));

    ADD_FONT(engine, arial, "./assets/fonts/arial.ttf");
    insert_states(engine);
    my_vec_push(map_textures, &brick);
    my_vec_push(map_textures, &door);
    my_vec_push(map_textures, &player_spawner);
    push_asset(&engine->asset_server,
        "map_textures",
        map_textures,
        free_spr
    );
    push_asset(&engine->asset_server,
        "sprites",
        new_vec(sizeof(obj_t), 30),
        my_vec_free_allocated
    );
}
