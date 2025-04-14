/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include "hashtable.h"
#include "vec.h"
#include "engine.h"
#include "my.h"

static void render_sprites(
    engine_t *engine,
    NOUSED entity_t *entity,
    sfSprite *sprite
)
{
    sfRenderWindow_drawSprite(
        engine->window,
        sprite,
        NULL
    );
}

void add_sprite_features(
    const char *key,
    engine_t *engine,
    entity_t *entity
)
{
    feature_t *feature = my_vec_emplace(&entity->features);
    sfSprite *sprite = sfSprite_create();

    feature->data = sprite;
    sfSprite_setTexture(
        sprite,
        GET(engine->asset_server.textures,
            (char *) key
        ),
        sfTrue
    );
    feature->update = (void *) render_sprites;
    feature->free_func = (void *) sfSprite_destroy;
}
