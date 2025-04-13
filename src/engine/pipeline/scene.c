/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "pipeline.h"

static void update_prev_scene(
    engine_t *engine
)
{
    static scene_t *old_scene = NULL;

    if (old_scene != engine->current_scene) {
        sfRenderWindow_setMouseCursor(
            engine->window, engine->available_cursor.normal);
        old_scene = engine->current_scene;
    }
}

void process_scene(engine_t *engine, scene_t *scene)
{
    entity_t *entities = scene->entities.data;
    size_t len = scene->entities.length;
    sfRenderWindow *window = engine->window;

    if (scene->update)
        scene->update(engine);
    for (size_t i = 0; i < len; i++) {
        process_entity(engine, window, &entities[i]);
    }
    update_prev_scene(engine);
}
