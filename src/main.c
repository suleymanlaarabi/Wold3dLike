/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <stddef.h>
#include "engine.h"
#include "map.h"
#include "scene.h"
#include "vec.h"
#include "settings.h"
#include <sys/mman.h>

static sfSprite *sprite_from_texture(sfTexture *texture)
{
    sfSprite *spr = sfSprite_create();

    sfSprite_setTexture(spr, texture, sfTrue);
    return spr;
}

static void insert_asset(engine_t *engine)
{
    my_vec_t *map_textures = new_vec(sizeof(sfSprite *), MAP_EL_LEN);

    my_vec_push(map_textures,
        sprite_from_texture(GET_TEXTURE(engine, brick)));
    my_vec_push(map_textures,
        sprite_from_texture(GET_TEXTURE(engine, door)));
    push_asset(
        &engine->asset_server,
        "map_textures",
        map_textures,
        my_vec_free_allocated
    );
}

int main(void)
{
    engine_t *engine = create_engine("The Wolf3D", "./assets/ui/icon.png");

    ADD_FONT(engine, arial, "./assets/fonts/arial.ttf");
    ADD_SOUND(engine, gun_shot, "./assets/sounds/gun_shot.ogg");
    BUILD_SCENE(engine, editmap);
    BUILD_SCENE(engine, menu);
    BUILD_SCENE(engine, settings);
    BUILD_SCENE(engine, game);
    SET_SCENE(engine, menu);
    insert_asset(engine);
    run_engine(engine);
    return 0;
}
