/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "vec.h"
#include <SFML/System/Vector2.h>
#include <stdlib.h>

void add_tiled_feature(entity_t *entity)
{
    feature_t *feature = my_vec_emplace(&entity->features);

    feature->data = NULL;
    feature->update = NULL;
    feature->free_func = free;
    map_feature(entity, TILED_SPRITE, feature);

}
