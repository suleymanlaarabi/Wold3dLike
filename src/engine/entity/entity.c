/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/CircleShape.h>
#include <stdlib.h>
#include "engine.h"
#include "hashtable.h"
#include "vec.h"

entity_t *create_entity(entity_t *entity, entity_update_t update)
{
    *entity = (entity_t) {0};
    my_vec_init(&entity->features, sizeof(feature_t), 30);
    entity->update = update;
    entity->type = ENTITY_NONE;
    entity->th_update = NULL;
    return entity;
}

void map_entity(engine_t *engine, entity_t *entity, const char *key)
{
    ht_insert(engine->entity_map, (char *) key, entity);
}

entity_t *get_mapped_entity(engine_t *engine, const char *key)
{
    return ht_get(engine->entity_map, (char *) key);
}

void free_entity(entity_t *entity)
{
    feature_t *features = entity->features.data;
    uint len = entity->features.length;

    if (entity->free_func != NULL)
        entity->free_func(entity->data);
    if (entity->type == ENTITY_SPRITE)
        sfSprite_destroy(entity->element.sprite);
    if (entity->type == ENTITY_CIRCLE_SHAPE)
        sfCircleShape_destroy(entity->element.circle);
    for (uint i = 0; i < len; i++) {
        if (features[i].free_func != NULL)
            features[i].free_func(features[i].data);
    }
    my_vec_free(&entity->features);
}
