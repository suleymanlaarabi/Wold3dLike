/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"

void process_entity(
    engine_t *engine,
    sfRenderWindow *window,
    entity_t *entity
)
{
    uint features_len = entity->features.length;
    feature_t *features = entity->features.data;

    if (entity->type == ENTITY_SPRITE) {
        sfRenderWindow_drawSprite(
            window,
            entity->element.sprite, NULL
        );
    }
    for (uint i = 0; i < features_len; i++)
        features[i].update(engine, entity, features[i].data);
    if (entity->update)
        entity->update(engine, entity);
}
