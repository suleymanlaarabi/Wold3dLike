/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include <SFML/Window.h>
#include <stddef.h>
#include <stdlib.h>
#include <sys/types.h>
#include "vec.h"
#include "engine.h"
#include "hashtable.h"

static void create_pool_event(scene_t *scene)
{
    for (uint i = 0; i < sfEvtCount; i++) {
        my_vec_init(&scene->event_handlers[i], sizeof(event_handler_t), 4);
    }
    for (uint i = 0; i < sfKeyCount; i++) {
        my_vec_init(&scene->events_list[i], sizeof(event_t), 5);
    }
}

scene_t *create_scene(scene_func_t update)
{
    scene_t *scene = malloc(sizeof(scene_t));

    scene->data = NULL;
    scene->free_func = NULL;
    scene->exit = NULL;
    scene->start = NULL;
    scene->update = update;
    my_vec_init(&scene->entities, sizeof(entity_t), 30);
    create_pool_event(scene);
    return scene;
}

void add_scene(add_scene_t scene_builder, char *key, engine_t *engine)
{
    scene_t *new_scene = create_scene(NULL);

    scene_builder(engine, new_scene);
    ht_insert(engine->scenes, key, new_scene);
}

void free_scene(scene_t *scene)
{
    entity_t *entities = scene->entities.data;
    size_t len = scene->entities.length;

    if (scene->data && scene->free_func)
        scene->free_func(scene->data);
    for (size_t i = 0; i < len; i++)
        free_entity(&entities[i]);
    my_vec_free(&scene->entities);
    for (uint i = 0; i < sfKeyCount; i++)
        my_vec_free(&scene->events_list[i]);
    for (uint i = 0; i < sfEvtCount; i++)
        my_vec_free(&scene->event_handlers[i]);
    free(scene);
}

void add_event(
    scene_t *scene,
    sfKeyCode key,
    void (*func) (engine_t *, void *),
    void *data
)
{
    event_t evt = {
        .func = func,
        .data = data
    };

    my_vec_push(&scene->events_list[key], &evt);
}
