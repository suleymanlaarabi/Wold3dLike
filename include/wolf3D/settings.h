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
    #define MAX_SIZE_WIDTH 3840.0
    #define MAX_SIZE_HEIGHT 2160.0
    #define FULL_HD_WIDTH 1920.0
    #define FULL_HD_HEIGHT 1080.0
    #define HD_WIDTH 1280.0
    #define HD_HEIGHT 720.0

typedef struct {
    float rotation_speed;
    float window_width;
    float window_width_div_2;
    float window_height;
    float window_height_div_2;
    float num_ray;
} settings_t;

typedef struct {
    float width;
    float height;
} window_size_t;

void window_size_buttons(engine_t *engine, scene_t *new);
void change_window_size
(
    engine_t *engine, 
    NOUSED entity_t *entity, 
    window_size_t *window_size
);


#endif
