/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "factory.h"
#include "my.h"
#include "vec.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static void entity_prefab_func(
    NOUSED engine_t *engine,
    entity_t *entity,
    my_vec_t *data
)
{
    entity_factory_t *array = data->data;
    uint len = data->length;

    for (uint i = 0; i < len; i++) {
        array[i].func(engine, entity, array[i].data);
    }
    my_vec_free(data);
    free(data);
}

prefab_t factory_prefab(
    NOUSED uint unused,
    ...
)
{
    my_vec_t *prefab_data = new_vec(sizeof(entity_factory_t), 5);
    entity_factory_t factory;
    va_list list;

    va_start(list, unused);
    factory = va_arg(list, entity_factory_t);
    while (factory.data != NULL) {
        my_vec_push(prefab_data, &factory);
        factory = va_arg(list, entity_factory_t);
    }
    va_end(list);
    return (prefab_t) {
        .data = prefab_data,
        .func = (void *) entity_prefab_func
    };
}
