/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#ifndef __GAME_SCENE_UTILS_H__
    #define __GAME_SCENE_UTILS_H__
    #include "engine.h"
    #include "my.h"
    #define RGB(rc, gc, bc) ((sfColor) {.a = 255, .r = rc, .g = gc, .b = bc})

void change_scene_on_click(engine_t *engine,
    NOUSED entity_t *entity,
    char *data
);
void close_window_on_click(engine_t *engine);
void change_scene_event(engine_t *engine, char *key);
void change_sub_scene_event(engine_t *engine, char *key);

#endif
