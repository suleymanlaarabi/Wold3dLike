/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"

static void check_key_pressed(engine_t *engine, sfEvent *evt)
{
    event_t *events = NULL;
    size_t event_len = 0;

    if (evt->type == sfEvtKeyPressed && evt->key.code != -1) {
        events = engine->current_scene->events_list[evt->key.code].data;
        event_len = engine->current_scene->events_list[evt->key.code].length;
        for (uint i = 0; i < event_len; i++)
            events[i].func(engine, events[i].data);
    }
}

void analyze_event(engine_t *engine)
{
    sfRenderWindow *window = engine->window;

    engine->mouse_left = false;
    while (sfRenderWindow_pollEvent(window, &engine->evt)) {
        if (engine->evt.type == sfEvtClosed) {
            sfRenderWindow_close(window);
            continue;
        }
        if (engine->evt.type == sfEvtMouseButtonReleased) {
            engine->mouse_left = true;
            continue;
        }
        check_key_pressed(engine, &engine->evt);
    }
}
