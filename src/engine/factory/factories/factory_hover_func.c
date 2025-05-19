/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** hover_factory
*/

#include "engine.h"
#include "factory_hover.h"
#include "my.h"
#include "features/ui_features.h"


static void add_hover_func_data(
    NOUSED engine_t *engine,
    entity_t *entity,
    hover_func_action_t *data
)
{
    add_hovered_func(entity, data->mouse_on, data->mouse_off, data);
}

entity_factory_t factory_hover_func(on_action_t mouse_on,
    on_action_t mouse_off)
{
    return new_factory(SIZED_PTR(((hover_func_action_t){
        mouse_on,
        mouse_off
    })), add_hover_func_data);
}
