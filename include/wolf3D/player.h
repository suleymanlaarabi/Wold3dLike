/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_PLAYER_H_
    #define __WOLF_PLAYER_H_
    #include "raycast.h"
    #define FOV 1.0471975512
    #define FOV_DIV_2 0.52359877559
    #define ROTATION_SPEED 0.05f
    #define ANGLE_STEP 0.00054541539
    #define MOVE_SPEED 2.5f
    #define WINDOW_WIDTH 1920.
    #define WINDOW_WIDTH_DIV_2 960
    #define WINDOW_HEIGHT 1080.
    #define WINDOW_HEIGHT_DIV_2 540.
    #define NUM_RAYS WINDOW_WIDTH
    #include "engine.h"
    #include "service/map.h"
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

typedef struct {
    float x;
    float y;
    float angle;
    wall_renderer_t renderer;
} player_t;

void cast_player_rays(
    wolf_map_t *map,
    player_t *player
);

// VIEW
entity_t *new_player_view(
    engine_t *engine,
    scene_t *scene
);

#endif
