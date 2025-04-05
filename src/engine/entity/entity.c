/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include "vec.h"
#include <SFML/Graphics.h>
#include <engine/engine.h>
#include <stdio.h>

entity_t *create_entity(entity_t *entity, entity_update_t update)
{
    my_vec_init(&entity->features, sizeof(feature_t), 10);
    entity->update = update;
    entity->element.sprite = NULL;
    entity->type = ENTITY_NONE;
    entity->free_func = NULL;
    entity->data = NULL;
    return entity;
}

void free_entity(entity_t *entity)
{
    feature_t *features = entity->features.data;
    uint len = entity->features.length;

    if (entity->free_func != NULL)
        entity->free_func(entity->data);
    if (entity->type == ENTITY_SPRITE)
        sfSprite_destroy(entity->element.sprite);
    for (uint i = 0; i < len; i++) {
        if (features[i].free_func != NULL)
            features[i].free_func(features[i].data);
    }
    my_vec_free(&entity->features);
}
