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
    #include <SFML/Config.h>
    #include <SFML/Graphics.h>
    #include <stdbool.h>
    #include "player.h"
    #define MAX_INPUT_LENGTH 128
    #define MINIMAP_PIXEL_SIZE 256.0f

static const sfVector2f minimap_pos = { MINIMAP_POS_X, MINIMAP_POS_Y };
static const sfVector2f minimap_size = { 256.0f, 256.0f };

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
    bool state;
    sfUint8 opacity;
    sfRectangleShape *shape;
    sfCircleShape *circle;
    float size;
} minimap_t;

typedef struct map_dimensions {
    int radius;
    int player_x, player_y;
    int min_x, max_x;
    int min_y, max_y;
    int display_len_x, display_len_y;
    float size;
    float player_fx;
    float player_fy;
} map_dimensions_t;

typedef struct {
    minimap_t *shapes;
    sfRenderWindow *window;
    wolf_map_t *map;
    map_dimensions_t dim;
} draw_context_t;

void draw_map(engine_t *engine, entity_t *entity);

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
