/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __GAME_ENTITY_KIT_H__
    #define __GAME_ENTITY_KIT_H__
    #include "engine.h"
#include "map.h"
    #define FOV (M_PI / 3)
    #define ROTATION_SPEED 0.05f
    #define MOVE_SPEED 2.5f
    #define WINDOW_WIDTH 1920.
    #define WINDOW_HEIGHT 1080.
    #define NUM_RAYS WINDOW_WIDTH

typedef struct {
    float x;
    float y;
    float angle;
} Player;

entity_t *create_background_entity(
    scene_t *scene,
    sfTexture *texture
);
entity_t *create_button_entity(
    scene_t *scene,
    sfTexture *texture
);
void new_window(
    engine_t *engine,
    scene_t *scene
);
void create_map2d_entity(
    engine_t *engine,
    scene_t *scene,
    const char *map_path
);

// Player
entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
);
void update_player_position(wolf_map_t *map, Player *player);
void update_player_angle(Player *player);
void render_wall_column(
    sfRenderWindow *window,
    int column,
    float wall_height,
    sfColor color
);
void draw_floor_and_ceiling(sfRenderWindow *window);
void cast_all_rays(
    wolf_map_t *map,
    sfRenderWindow *window,
    Player *player
);
#endif
