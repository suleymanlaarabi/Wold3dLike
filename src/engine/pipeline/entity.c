/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System.h>

static __inline__ void draw_entity(entity_t *entity, sfRenderWindow *window)
{
    switch (entity->type) {
        case ENTITY_SPRITE:
            return sfRenderWindow_drawSprite(window,
                entity->element.sprite, NULL);
        case ENTITY_CIRCLE_SHAPE:
            return sfRenderWindow_drawCircleShape(window,
                entity->element.circle, NULL);
        default:
            return;
    }
}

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
    draw_entity(entity, window);
}
