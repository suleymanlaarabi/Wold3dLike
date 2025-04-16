/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Config.h>
#include <SFML/System.h>
#include <stdlib.h>
#include "engine.h"
#include "entity_utils.h"
#include "factory.h"
#include "hashtable.h"
#include "my.h"

static void position_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    sfVector2f *data
)
{
    set_position(entity, VECF(data->x, data->y));
    free(data);
}

entity_factory_t factory_position(float x, float y)
{
    return new_factory(SIZED_PTR(VECF(x, y)), position_factory_func);
}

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

static void data_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    void *data
)
{
    entity->data = data;
}

entity_factory_t factory_entity_data(void *data)
{
    return (entity_factory_t) {
        .data = data,
        .func = data_factory_func
    };
}
