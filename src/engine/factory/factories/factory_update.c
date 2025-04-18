/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "my.h"

static void update_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    entity_update_t update_func
)
{
    entity->update = update_func;
}

entity_factory_t factory_update(entity_update_t update)
{
    return (entity_factory_t) {
        .data = update,
        .func = (void *) update_factory_func
    };
}
