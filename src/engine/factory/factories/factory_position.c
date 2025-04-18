/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_position
*/

#include "factory_position.h"
#include "entity_utils.h"
#include <SFML/System/Vector2.h>

static void position_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    position_action_t *data
)
{
    set_position(entity, data->position);
    if (data->set_origin)
        set_origin(entity);
    free(data);
}

entity_factory_t factory_position(float x, float y, bool set_origin)
{
    return new_factory(SIZED_PTR(((position_action_t){
        .position = VECF(x, y),
        .set_origin = set_origin
    })), position_factory_func);
}
