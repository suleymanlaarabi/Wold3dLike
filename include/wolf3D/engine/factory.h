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
    #include "sprite_features.h"
    #define FACTORY_NULL ((entity_factory_t) { .data = NULL })
    #define FACTORY(e, s, ...) entity_factory(e, s, __VA_ARGS__, FACTORY_NULL)
    #define FUNC_DATA(f, d) ((func_data_t) {func = f, .data = d})

typedef struct {
    void *func;
    void *data;
} func_data_t;

typedef struct {
    char *mouse_on;
    char *mouse_off;
} hover_action_t;

typedef void (*entity_factory_func_t) (
    engine_t *engine, entity_t *, void *
);

typedef struct {
    entity_factory_func_t func;
    void *data;
} entity_factory_t;

typedef void (*click_func_t) (engine_t *, entity_t *, void *);

void *factory_data(void *elem, size_t size);
entity_t *entity_factory(
    engine_t *engine,
    scene_t *scene,
    ...
);
entity_factory_t new_factory(sized_ptr_t ptr, void *func);

entity_factory_t factory_position(float x, float y);
entity_factory_t factory_sprite(const char *key);
entity_factory_t factory_click(click_func_t func, void *data);
entity_factory_t factory_hover(char *mouse_on, char *mouse_off);
entity_factory_t factory_entity_data(void *data);
entity_factory_t factory_update(entity_update_t update);
entity_factory_t factory_tiles_animation(sprite_sheet_animation_t *sheet);
entity_factory_t factory_bouncing(void);

#endif
