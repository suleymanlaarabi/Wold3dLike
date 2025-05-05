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
    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include "player.h"
    #include "raycast.h"
    #define MAX_INPUT_LENGTH 128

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
sfSprite *sprite_sized_by_rect(sfRectangleShape *rect);

// Minimap
typedef struct {
    sfRectangleShape *shape;
    sfCircleShape *circle;
    float size;
} minimap_t;

void create_minimap(
    engine_t *engine,
    scene_t *scene
);


// TextBox
typedef struct {
    sfRectangleShape* box;
    sfText* text;
    sfFont* font;
    char input[MAX_INPUT_LENGTH];
    size_t input_length;
    sfRectangleShape* cursor;
    bool enable;
} textbox_t;

entity_t *textbox_entity(
    engine_t *engine,
    scene_t *scene,
    sfVector2f position,
    sfVector2f size
);

// Player
entity_t *create_player_entity(
    engine_t *engine,
    scene_t *scene
);
void update_player_position(
    wolf_map_t *map,
    player_t *player,
    float delta_time
);
void update_player_angle(
    engine_t *engine,
    player_t *player
);
void draw_floor_and_ceiling(wall_renderer_t *renderer);
void cast_all_rays(
    wolf_map_t *map,
    sfRenderWindow *window,
    player_t *player
);
entity_t *create_player_view_entity(
    engine_t *engine,
    scene_t *scene
);
#endif
