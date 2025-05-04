/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "ui_features.h"
#include "vec.h"
#include "my.h"

static void on_clickable_update(
    NOUSED engine_t *engine,
    NOUSED entity_t *entity,
    action_t *data
)
{
    sfFloatRect bounds = sfSprite_getGlobalBounds(entity->element.sprite);

    if (engine->mouse_left &&
        sfFloatRect_contains(&bounds, engine->mouse_pos.x, engine->mouse_pos.y)
    ) {
        engine->mouse_left = false;
        data->on_action(engine, entity, data->data);
    }
}

static void set_current_scene(
    engine_t *engine,
    char *scene_name
)
{
    engine->current_scene = ht_get(engine->scenes, scene_name);
}

static void change_scene(
    engine_t *engine,
    NOUSED entity_t *entity,
    const char *name
)
{
    command_t *commands = my_vec_emplace(&engine->commands_pool);

    commands->data = VOID(name);
    commands->func = VOID(set_current_scene);
}

entity_t *clickable_scene(
    entity_t *entity,
    const char *scene_name
)
{
    add_clickable(entity, (void *) change_scene, (void *) scene_name);
    return entity;
}

entity_t *add_clickable(
    entity_t *entity,
    on_action_t on_click,
    void *data
)
{
    action_t *clickable_data = malloc(sizeof(action_t));

    clickable_data->data = data;
    clickable_data->on_action = on_click;
    create_feature(
        my_vec_emplace(&entity->features),
        (void *) on_clickable_update,
        clickable_data
    )->free_func = free;
    return entity;
}

entity_t *add_hover(
    entity_t *entity,
    on_action_t on_click,
    void *data
)
{
    action_t *hover_data = malloc(sizeof(action_t));

    hover_data->data = data;
    hover_data->on_action = on_click;
    create_feature(
        my_vec_emplace(&entity->features),
        (void *) on_clickable_update,
        hover_data
    )->free_func = free;
    return entity;
}
