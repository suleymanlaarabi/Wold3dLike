/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#include <stdlib.h>
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "engine.h"
#include "obj.h"
#include "vec.h"
#include "my.h"

static void on_interactable_update(
    NOUSED engine_t *engine,
    NOUSED entity_t *entity,
    obj_interaction_t *data
)
{
    if (data->obj->dist < 5.) {
        data->func(engine, data->obj);
    }
}

entity_t *add_interactable(
    entity_t *entity,
    obj_update_t func,
    wolf_obj_t *obj
)
{
    obj_interaction_t *interaction_data = malloc(sizeof(obj_interaction_t));

    interaction_data->func = func;
    interaction_data->obj = obj;
    create_feature(
        my_vec_emplace(&entity->features),
        (void *) on_interactable_update,
        interaction_data
    )->free_func = free;
    return entity;
}
