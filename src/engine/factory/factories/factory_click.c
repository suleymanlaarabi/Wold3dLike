/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory_click.h"
#include "my.h"
#include "features/ui_features.h"

static void add_click_data(
    NOUSED engine_t *engine,
    entity_t *entity,
    func_data_t *func_data
)
{
    add_clickable(entity, func_data->func, func_data->data);
    free(func_data);
}

entity_factory_t factory_click(click_func_t func, void *data)
{
    return new_factory(
        SIZED_PTR(FUNC_DATA(func, data)),
        add_click_data
    );
}
