/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <stdlib.h>
#include <SFML/Graphics.h>
#include "features/ui_features.h"
#include "engine.h"
#include "vec.h"

static void on_hover_entity(
    engine_t *engine,
    entity_t *entity,
    action_t *data
)
{
    sfFloatRect bounds = sfSprite_getGlobalBounds(entity->element.sprite);

    if (
        sfFloatRect_contains(&bounds, engine->mouse_pos.x, engine->mouse_pos.y)
    ) {
        data->on_action(engine, entity, data->data);
        data->state = (void *) true;
    } else if (data->state && data->on_end) {
        data->on_end(engine, entity, data->data);
        data->state = (void *) false;
    }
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

entity_t *add_hovered_func(
    entity_t *entity,
    on_action_t on_hovered,
    on_action_t on_end,
    void *data
)
{
    action_t *action_data = malloc(sizeof(action_t));

    action_data->on_action = on_hovered;
    action_data->data = data;
    action_data->on_end = on_end;
    action_data->state = false;
    create_feature(
        my_vec_emplace(&entity->features),
        (void *) on_hover_entity,
        action_data
    )->free_func = (void *) free_action;
    return entity;
}
