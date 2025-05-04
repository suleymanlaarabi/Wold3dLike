/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include <SFML/Window/Event.h>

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

void add_event_handler(
    scene_t *scene,
    sfEventType type,
    void (*func) (engine_t *, sfEvent *evt, void *),
    void *data
)
{
    event_handler_t event = {
        .data = data,
        .func = (void *) func
    };

    my_vec_push(&scene->event_handlers[type], &event);
}
