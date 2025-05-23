/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_RAYCAST_RENDERER_H_
    #define __WOLF_RAYCAST_RENDERER_H_
    #include "engine.h"
    #include "camera.h"
    #include "vec.h"
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

typedef struct {
    sfIntRect rect;
    sfSprite *spr;
    sfRectangleShape *wall;
    sfRenderWindow *window;
    float top;
    my_vec_t *assets;
} wall_renderer_t;

typedef struct {
    wall_renderer_t wall_renderer;
    camera_t camera;
    sfSprite *interaction_sprite;
} world_renderer_t;

void init_wall_renderer(
    engine_t *engine,
    wall_renderer_t *renderer
);

void init_world_renderer(
    world_renderer_t *renderer,
    engine_t *engine
);

#endif
