/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include <SFML/Window/Event.h>
#include <SFML/Window/Joystick.h>
#include <stdio.h>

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

static void check_key_evt(engine_t *engine, sfEvent *evt)
{
    event_handler_t *events = NULL;
    uint event_len = 0;

    events = engine->current_scene->event_handlers[evt->type].data;
    event_len = engine->current_scene->event_handlers[evt->type].length;
    for (uint i = 0; i < event_len; i++)
        events[i].func(engine, evt, events[i].data);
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
        if (engine->evt.type == sfEvtJoystickButtonPressed &&
            sfJoystick_isButtonPressed(0, 7)) {
            engine->mouse_left = true;
            continue;
        }
        check_key_pressed(engine, &engine->evt);
        check_key_evt(engine, &engine->evt);
    }
}
