/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include <engine/engine.h>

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
