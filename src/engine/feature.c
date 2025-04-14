/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include "engine.h"

feature_t *create_feature(
    feature_t *feature,
    feature_update_t update,
    void *data
)
{
    feature->data = data;
    feature->update = update;
    feature->free_func = NULL;
    return feature;
}

void map_feature(entity_t *entity, mapped_feature_t type, feature_t *feature)
{
    entity->mapped_features[type] = feature;
}

feature_t *get_mapped_feature(entity_t *entity, mapped_feature_t type)
{
    return entity->mapped_features[type];
}
