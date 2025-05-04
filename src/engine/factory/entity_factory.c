/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "my.h"
#include "vec.h"
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *factory_data(void *elem, size_t size)
{
    void *data = malloc(size);

    memcpy(data, elem, size);
    return data;
}

entity_factory_t new_factory(sized_ptr_t ptr, void *func)
{
    return (entity_factory_t) {
        .data = factory_data(ptr.ptr, ptr.size),
        .func = func
    };
}

entity_t *entity_factory(
    engine_t *engine,
    scene_t *scene,
    ...
)
{
    entity_t *entity = create_entity(
        my_vec_emplace(&scene->entities),
        NULL
    );
    entity_factory_t factory;
    va_list list;

    va_start(list, scene);
    factory = va_arg(list, entity_factory_t);
    while (factory.data != NULL) {
        factory.func(engine, entity, factory.data);
        factory = va_arg(list, entity_factory_t);
    }
    va_end(list);
    return entity;
}

void factorizz(
    engine_t *engine,
    scene_t *scene,
    ...
)
{
    entity_t *entity = NULL;
    entity_factory_t factory;
    va_list list;

    va_start(list, scene);
    factory = va_arg(list, entity_factory_t);
    while (factory.data != NULL) {
        entity = create_entity(
            my_vec_emplace(&scene->entities),
            NULL
        );
        factory.func(engine, entity, factory.data);
        factory = va_arg(list, entity_factory_t);
    }
    va_end(list);
}
