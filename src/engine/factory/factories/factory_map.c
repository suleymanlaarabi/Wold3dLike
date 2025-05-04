/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** factory_position
*/

#include "engine.h"
#include "factory.h"
#include <SFML/System.h>

static void map_factory_func(
    engine_t *engine,
    entity_t *entity,
    const char *key
)
{
    map_entity(engine, entity, key);
}

entity_factory_t factory_map(const char *key)
{
    return (entity_factory_t) {
        .data = (void *) key,
        .func = (void *) map_factory_func
    };
}
