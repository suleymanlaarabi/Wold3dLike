/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** settings
*/

#ifndef INCLUDED_SETTINGS_H
    #define INCLUDED_SETTINGS_H
    #include "engine.h"
    #include "my.h"
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <stdbool.h>
    #define MAX_SIZE_WIDTH 3840.0
    #define MAX_SIZE_HEIGHT 2160.0
    #define FULL_HD_WIDTH 1920.0
    #define FULL_HD_HEIGHT 1080.0
    #define HD_WIDTH 1280.0
    #define HD_HEIGHT 720.0
    #define RECT_THICKNESS 12.5
    #define SLIDER_CIRCLE_RADIUS 20.0
    #define SLIDER_HEIGHT 15.0
    #define DEAD_ZONE 20.0

typedef struct {
    bool full_screen;
    uint rotation_speed;
    float window_width;
    float window_width_div_2;
    float window_height;
    float window_height_div_2;
    float num_ray;
    uint music_volume;
    uint sound_effect_volume;
} settings_t;

typedef struct {
    float width;
    float height;
} window_size_t;

typedef struct {
    sfRectangleShape *rect_shape;
    sfCircleShape *circle_shape;
    sfVector2f pos;
    uint *level;
} slider_t;

void window_size_buttons(engine_t *engine, scene_t *new);
void change_window_size
(
    engine_t *engine,
    NOUSED entity_t *entity,
    window_size_t *window_size
);

entity_t *build_slider(engine_t *engine, scene_t *scene, sfVector2f pos,
    uint *level);
void init_set(engine_t *engine, scene_t *scene);
void music_manager(engine_t *engine, scene_t *new);
void sound_effect_manager(engine_t *engine, scene_t *new);
void mouse_sensibilty(engine_t *engine, scene_t *new);
void settings(engine_t *engine, scene_t *new);

#endif
