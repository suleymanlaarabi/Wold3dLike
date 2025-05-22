/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "pipeline.h"
#include <SFML/System/Thread.h>

static __inline__ void update_prev_scene(
    engine_t *engine
)
{
    static scene_t *old_scene = NULL;

    if (old_scene != engine->current_scene) {
        sfRenderWindow_setMouseCursor(
            engine->window, engine->available_cursor.normal);
        if (engine->current_scene->start)
            engine->current_scene->start(engine, engine->current_scene);
        if (old_scene && old_scene->exit) {
            old_scene->exit(engine, old_scene);
        }
        old_scene = engine->current_scene;
    }
}

static __inline__ void process_th_update(
    th_process_t *data
)
{
    entity_t *entity = data->entity;
    uint len = data->len;
    engine_t *engine = data->engine;

    for (uint i = 0; i < len; i++) {
        if (entity->th_update)
            entity->th_update(engine, entity);
    }
}

void process_scene(engine_t *engine, scene_t *scene)
{
    entity_t *entities = scene->entities.data;
    size_t len = scene->entities.length;
    sfRenderWindow *window = engine->window;
    th_process_t th_data = {
        .entity = scene->entities.data,
        .len = scene->entities.length,
        .engine = engine
    };
    sfThread *th = sfThread_create((void *) process_th_update, &th_data);

    sfThread_launch(th);
    if (scene->update)
        scene->update(engine, scene);
    for (size_t i = 0; i < len; i++) {
        process_entity(engine, window, entities + i);
    }
    sfThread_destroy(th);
    update_prev_scene(engine);
}
