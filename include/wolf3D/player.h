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
    #include "sprite_features.h"
    #include "vec.h"
    #include <SFML/System.h>
    #include <SFML/Graphics.h>
#include <SFML/System/Vector2.h>

    #define WINDOW_WIDTH 1920.f
    #define WINDOW_HEIGHT 1080.f
    #define WINDOW_WIDTH_DIV_2 960.f
    #define WINDOW_WIDTH_DIV_4 480.f
    #define WINDOW_WIDTH_DIV_2_ADD_2 1440.f
    #define FOV 1.0471975511965976
    #define FOV_DIV_2 0.5235987755982988
    #define TAN_FOV_D2 0.5773502691896257
    #define WINDOWD2TAN 3325.537551628214
    #define MOVE_SPEED 270.0f
    #define ROTATION_SPEED 0.2f
    #define ANGLE_STEP 0.000545415386
    #define COS_STEP 0.9999998512636817
    #define SIN_STEP 0.0005454153586606204
    #define ROTATION_SPEED 0.2f
    #define WINDOW_WIDTH_DIV_2_ADD_2 1440.f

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
    int munitions;
    float dammmage;
    sfVector2f scale;
    sfVector2f pos;
    sprite_sheet_animation_t sprite_sheet;
    char *texture;
} gun_t;

typedef struct {
    int ammo;
    float life;
    float light;
    bool light_enabled;
    my_vec_t guns;
    uint current_gun;
} player_inventory_t;

typedef struct {
    world_renderer_t renderer;
    player_inventory_t inventory;
    my_vec_t objs;
    my_vec_t players;
    sfVector2f dir;
} player_t;

void cast_player_rays(
    engine_t *engine,
    wolf_map_t *map,
    player_t *player
);

void init_precalculated_rays(void);

void render_wall_column(
    player_t *player,
    raycast_result_t result,
    float wall_height,
    int column
);

void draw_objs(
    engine_t *engine,
    player_t *player,
    my_vec_t *vec,
    raycast_result_t *rays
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

my_vec_t *get_player_objs(player_t *player);
void online_managers(engine_t *engine, scene_t *new);
void toggle_flash_light(engine_t *engine);
void increase_flash_light(engine_t *engine);
player_t *init_player(engine_t *engine);
void load_guns(
    my_vec_t *guns
);
#endif
