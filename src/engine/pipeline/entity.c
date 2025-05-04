/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include <SFML/Graphics/RenderWindow.h>

void process_entity(
    engine_t *engine,
    sfRenderWindow *window,
    entity_t *entity
)
{
    uint features_len = entity->features.length;
    feature_t *features = entity->features.data;

    for (uint i = 0; i < features_len; i++)
        features[i].update(engine, entity, features[i].data);
    if (entity->update)
        entity->update(engine, entity);
    if (entity->type == ENTITY_SPRITE)
        return sfRenderWindow_drawSprite(
            window,
            entity->element.sprite, NULL
        );
    if (entity->type == ENTITY_CIRCLE_SHAPE)
        return sfRenderWindow_drawCircleShape(
            window,
            entity->element.circle, NULL
        );
}
