/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** bouncing_factory
*/

#include "engine.h"
#include "factory.h"
#include "my.h"
#include "features/ui_features.h"

static void add_bouncing_data(
    NOUSED engine_t *engine,
    entity_t *entity
)
{
    add_bouncing_func(entity);
}

entity_factory_t factory_bouncing(void)
{
    return new_factory((sized_ptr_t){0}, add_bouncing_data);
}
