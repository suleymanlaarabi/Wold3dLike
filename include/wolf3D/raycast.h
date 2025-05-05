/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_RAYCAST_H_
    #define __WOLF_RAYCAST_H_
    #include "engine.h"
    #include "map.h"
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

// DDA
typedef struct {
    sfVector2i map;
    sfVector2f delta;
    sfVector2f side;
    sfVector2i step;
    float perp_wall_dist;
} dda_state_t;

typedef struct {
    sfVector2f start;
    sfVector2f direction;
} raycast_t;

typedef struct {
    bool is_side_left;
    float distance;
    int wallx;
} raycast_result_t;

float cast_single_ray(wolf_map_t *map, raycast_t ray);
raycast_result_t cast_ray(wolf_map_t *map, raycast_t ray);

typedef struct {
    sfIntRect rect;
    sfSprite *spr;
    sfRectangleShape *wall;
    sfRenderWindow *window;
    float top;
} wall_renderer_t;

void init_wall_renderer(
    engine_t *engine,
    wall_renderer_t *renderer
);

#endif
