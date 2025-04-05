/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include "engine/engine.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

static void process_entity(
    engine_t *engine,
    sfRenderWindow *window,
    entity_t *entity
)
{
    uint features_len = entity->features.length;
    feature_t *features = entity->features.data;

    if (entity->type == ENTITY_SPRITE) {
        sfRenderWindow_drawSprite(
            window,
            entity->element.sprite, NULL
        );
    }
    for (uint i = 0; i < features_len; i++)
        features[i].update(engine, entity, features[i].data);
    if (entity->update)
        entity->update(engine, entity);
}

static void process_scene(engine_t *engine, scene_t *scene)
{
    entity_t *entities = scene->entities.data;
    size_t len = scene->entities.length;
    sfRenderWindow *window = engine->window;

    for (size_t i = 0; i < len; i++) {
        process_entity(engine, window, &entities[i]);
    }
}

void add_char_to_string(char **dest, char c)
{
    size_t len = (*dest) ? strlen(*dest) : 0;

    *dest = realloc(*dest, len + 2);
    (*dest)[len] = c;
    (*dest)[len + 1] = '\0';
}

void handle_key_released(sfEvent event, char **text)
{
    char c;

    if (event.type == sfEvtKeyReleased) {
        if (event.key.code >= sfKeyA && event.key.code <= sfKeyZ) {
            c = 'a' + (event.key.code - sfKeyA);
            add_char_to_string(text, c);
            return;
        }
        if (event.key.code == sfKeySpace) {
            add_char_to_string(text, ' ');
            return;
        }
        if (event.key.code == sfKeyBackspace && *text && strlen(*text) > 0) {
            (*text)[strlen(*text) - 1] = '\0';
            return;
        }
    }
}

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

static void analyze_event(engine_t *engine)
{
    sfEvent evt;
    sfRenderWindow *window = engine->window;

    engine->mouse_left = false;
    while (sfRenderWindow_pollEvent(window, &evt)) {
        if (evt.type == sfEvtClosed) {
            sfRenderWindow_close(window);
            continue;
        }
        if (evt.type == sfEvtMouseButtonReleased) {
            engine->mouse_left = true;
            continue;
        }
        check_key_pressed(engine, &evt);
    }
}

static void update_mouse_pos(engine_t *engine)
{
    sfVector2u window_size = sfRenderWindow_getSize(engine->window);
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(engine->window);
    float scale_x = 1920.0f / window_size.x;
    float scale_y = 1080.0f / window_size.y;

    engine->mouse_pos.x = mouse_pos.x * scale_x;
    engine->mouse_pos.y = mouse_pos.y * scale_y;
}

static void process_commands(
    engine_t *engine
)
{
    command_t *commands = engine->commands_pool.data;
    uint len = engine->commands_pool.length;

    for (uint i = 0; i < len; i++) {
        commands[i].func(engine, commands[i].data);
    }
}

void run_engine(engine_t *engine)
{
    sfRenderWindow *window = engine->window;
    static scene_t *old_scene = NULL;
    sfClock *clock = sfClock_create();

    old_scene = engine->current_scene;
    if (engine->current_scene == NULL)
        return;
    while (sfRenderWindow_isOpen(window)) {
        update_mouse_pos(engine);
        engine->delta_time = sfTime_asSeconds(sfClock_restart(clock));
        analyze_event(engine);
        sfRenderWindow_clear(window, sfBlack);
        process_scene(engine, engine->current_scene);
        process_commands(engine);
        sfRenderWindow_display(window);
        if (old_scene != engine->current_scene) {
            sfRenderWindow_setMouseCursor(window,
                engine->available_cursor.normal);
            old_scene = engine->current_scene;
        }
    }
    free_engine(engine);
}
