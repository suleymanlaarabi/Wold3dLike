/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <SFML/System/Vector2.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include "features/ui_features.h"
#include "engine.h"
#include "vec.h"

void increase_decrease_scale(sfVector2f scale,
    sfVector2f origin_scale, int *scale_direction, float scale_factor)
{
    if (scale.x > (origin_scale.x * scale_factor) ||
        scale.y > (origin_scale.y * scale_factor))
        *scale_direction = 0;
    if (scale.x < (origin_scale.x) || scale.y < (origin_scale.y))
        *scale_direction = 1;
}

static void on_bouncing_entity(
    engine_t *engine,
    entity_t *entity,
    void *data
)
{
    float scale_factor = *(float *)data;
    sfVector2f scale = sfSprite_getScale(entity->element.sprite);
    sfVector2f origin_scale = (sfVector2f){1, 1};
    sfSprite *sprite = entity->element.sprite;
    static int scale_direction = 0;

    increase_decrease_scale(scale, origin_scale, &scale_direction, scale_factor);
    if (!scale_direction)
        sfSprite_setScale(sprite,
            (sfVector2f){scale.x -(0.1 * engine->delta_time),
            scale.y - (0.1 * engine->delta_time)});
    else
        sfSprite_setScale(sprite,
            (sfVector2f){scale.x + (0.1 * engine->delta_time),
            scale.y + (0.1 * engine->delta_time)});
}

static void free_action(
    action_t *action_data
)
{
    if (!action_data)
        return;
    if (action_data->data)
        free(action_data->data);
    free(action_data);
}

entity_t *add_bouncing_func(
    entity_t *entity,
    float *scale_factor
)
{
    create_feature(
        my_vec_emplace(&entity->features),
        (void *) on_bouncing_entity,
        scale_factor
    )->free_func = (void *) free;
    return entity;
}