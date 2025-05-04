/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** myworld program entry
*/

#ifndef __MY_ENGINE_FACTORY_H__
    #define __MY_ENGINE_FACTORY_H__
    #include "engine.h"
    #include "my.h"
    #include "my_macro.h"
    #define FACTORY_NULL ((entity_factory_t) { .data = NULL })
    #define FN FACTORY_NULL
    #define FACTORY(e, s, ...) entity_factory(e, s, __VA_ARGS__, FACTORY_NULL)
    #define PREFAB(...) factory_prefab(0, __VA_ARGS__, FACTORY_NULL)
    #define FUNC_DATA(f, d) ((func_data_t) {func = f, .data = d})
    #define PWR(x) PREFAB x
    #define FACTORIZZZ(e, n, ...) factorizz(e, n, __VA_ARGS__, FN)
    #define SPAWN(e, n, ...) factorizz(e, n, MACRO_MAP(PWR, __VA_ARGS__), FN)

typedef struct {
    void *func;
    void *data;
} func_data_t;

typedef void (*entity_factory_func_t) (
    engine_t *engine, entity_t *, void *
);

typedef struct {
    entity_factory_func_t func;
    void *data;
} entity_factory_t;

typedef entity_factory_t prefab_t;

entity_t *entity_factory(
    engine_t *engine,
    scene_t *scene,
    ...
);

entity_factory_t new_factory(sized_ptr_t ptr, void *func);
prefab_t factory_prefab(
    NOUSED uint unused,
    ...
);

void factorizz(
    engine_t *engine,
    scene_t *scene,
    ...
);

#endif
