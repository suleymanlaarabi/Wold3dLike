/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_sprite
*/

#include "hashtable.h"
#include "factory_sprite.h"

static void sprite_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    char *key
)
{
    entity->element.sprite = sfSprite_create();
    entity->type = ENTITY_SPRITE;
    sfSprite_setTexture(
        entity->element.sprite,
        GET(engine->asset_server.textures, key),
        sfTrue
    );
}

entity_factory_t factory_sprite(const char *key)
{
    return (entity_factory_t) {
        .data = (void *) key,
        .func = (void *) sprite_factory_func
    };
}
