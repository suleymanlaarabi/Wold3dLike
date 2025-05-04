/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_entity_data
*/

#include "factory_entity_data.h"

static void data_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    void *data
)
{
    entity->data = data;
}

entity_factory_t factory_entity_data(void *data)
{
    return (entity_factory_t) {
        .data = data,
        .func = data_factory_func
    };
}

static void free_data_factory_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    void *data
)
{
    entity->free_func = data;
}

entity_factory_t factory_entity_free(void *func)
{
    return (entity_factory_t) {
        .data = func,
        .func = free_data_factory_func
    };
}
