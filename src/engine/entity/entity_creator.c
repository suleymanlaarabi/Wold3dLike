/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include "engine.h"
#include "entity_utils.h"
#include "hashtable.h"
#include "vec.h"

entity_t *create_sprite_entity(
    entity_t *entity,
    sfTexture *texture,
    entity_update_t update
)
{
    create_entity(entity, update);
    entity->type = ENTITY_SPRITE;
    entity->element.sprite = sfSprite_create();
    sfSprite_setTexture(entity->element.sprite, texture, sfTrue);
    return entity;
}

entity_t *entity_with_sprite_position(
    engine_t *engine,
    scene_t *scene,
    char *texture_key,
    sfVector2f pos
)
{
    entity_t *entity = create_sprite_entity(
        my_vec_emplace(&scene->entities),
        GET(engine->asset_server.textures, texture_key),
        NULL
    );

    set_position(entity, pos);
    return entity;
}

entity_t *entity_with_sprite_scale(
    engine_t *engine,
    scene_t *scene,
    char *texture_key,
    sfVector2f scale
)
{
    entity_t *entity = create_sprite_entity(
        my_vec_emplace(&scene->entities),
        GET(engine->asset_server.textures, texture_key),
        NULL
    );

    set_scale(entity, scale);
    return entity;
}
