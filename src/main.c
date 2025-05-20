/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Sleep.h>
#include <SFML/System/Thread.h>
#include <SFML/System/Types.h>
#include <stddef.h>
#include "engine.h"
#include "hashtable.h"
#include "map.h"
#include "scene.h"
#include "vec.h"
#include <sys/mman.h>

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

static void insert_asset(engine_t *engine)
{
    my_vec_t *map_textures = new_vec(sizeof(sfSprite *), MAP_EL_LEN);
    sfSprite *brick = sprite_from_texture(GET_TEXTURE(engine, brick));
    sfSprite *door = sprite_from_texture(GET_TEXTURE(engine, door));

    my_vec_push(map_textures, &brick);
    my_vec_push(map_textures, &door);
    push_asset(
        &engine->asset_server,
        "map_textures",
        map_textures,
        free_spr
    );
    push_asset(
        &engine->asset_server,
        "sprites",
        new_vec(sizeof(obj_t), 30),
        my_vec_free_allocated
    );
}

int main(void)
{
    engine_t *engine = create_engine("The Wolf3D", "./assets/ui/icon.png");
    // sfThread *server_th = sfThread_create((void *) launch_server, NULL);
    // sfThread *client_th = sfThread_create((void *) launch_client, NULL);
    // sfThread *client_th2 = sfThread_create((void *) launch_client, NULL);

    ADD_FONT(engine, arial, "./assets/fonts/arial.ttf");
    ADD_SOUND(engine, gun_shot, "./assets/sounds/gun_shot.ogg");
    insert_asset(engine);
    BUILD_SCENE(engine, game);
    BUILD_SCENE(engine, editmap);
    BUILD_SCENE(engine, menu);
    BUILD_SCENE(engine, maps);
    SET_SCENE(engine, menu);
    // sfThread_launch(server_th);
    // sfSleep((sfTime) {.microseconds = 3000});
    // sfThread_launch(client_th);
    // sfThread_launch(client_th2);
    // sfThread_wait(server_th);
    run_engine(engine);
    return 0;
}
