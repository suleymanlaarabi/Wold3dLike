/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_PLAYER_H_
    #define __WOLF_PLAYER_H_
    #include "raycast.h"
    #include "renderer.h"
    #include <SFML/System.h>
    #include <SFML/Graphics.h>
    #define FOV 1.0471975512
    #define FOV_DIV_2 0.52359877559
    #define ROTATION_SPEED 0.2f
    #define ANGLE_STEP 0.00054541539
    #define COS_STEP 0.99999985126
    #define SIN_STEP 0.00054541536
    #define MOVE_SPEED 270.f
    #define WINDOW_WIDTH 1920
    #define WINDOW_WIDTH_DIV_2 960
    #define WINDOW_HEIGHT 1080.f
    #define WINDOW_HEIGHT_DIV_2 540.f
    #define NUM_RAYS WINDOW_WIDTH
    #define SPEED 7.
    #define AMPL 10.
    #define TILE_SIZE_MUL_WIDTH_DIV_2 57600
    #include "engine.h"
    #include "service/map.h"
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

typedef struct {
    int ammo;
    float life;
} player_inventory_t;

typedef struct {
    world_renderer_t renderer;
    player_inventory_t inventory;
} player_t;

void cast_player_rays(
    wolf_map_t *map,
    player_t *player
);
void cast_player_rays_simd(
    wolf_map_t *map,
    player_t *player
);
void cast_rays_auto(
    wolf_map_t *map,
    player_t *player
);
void cast_player_rays_neon(
    wolf_map_t *map,
    player_t *player
);
void init_precalculated_rays(void);

void render_wall_column(
    wall_renderer_t *rdr,
    raycast_result_t result,
    float wall_height,
    int column
);

// VIEW
entity_t *new_player_view(
    engine_t *engine,
    scene_t *scene
);

entity_t *player_life_entity(
    scene_t *scene,
    engine_t *engine,
    player_inventory_t *inventory
);

entity_t *create_player_ammo_entity(
    scene_t *scene,
    engine_t *engine
);

#endif
