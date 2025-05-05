/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_scale
*/

#include "factory_scale.h"
#include "entity_utils.h"
#include "my.h"
#include <SFML/System.h>

static void scale_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    scale_action_t *data
)
{
    set_scale(entity, data->scale);
    free(data);
}

entity_factory_t factory_scale(float x, float y)
{
    scale_action_t data = {
        .scale = VECF(x, y),
    };

    return new_factory(SIZED_PTR(data), scale_factory_func);
}
