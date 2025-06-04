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
    #define WINDOW_WIDTH 1920.f
    #define WINDOW_HEIGHT 1080.f
    #define WINDOW_WIDTH_DIV_2 960.f
    #define MOUSE_WIDTH 720
    #define MOUSE_HEIGHT 450
    #define WWD2 960.f
    #define WWD2U 960
    #define WINDOW_WIDTH_DIV_4 480.f
    #define WINDOW_WIDTH_DIV_2_ADD_2 1440.f
    #define WWD2_64 61440
    #define FOV 1.0471975511965976
    #define FOV_DIV_2 0.5235987755982988
    #define NEG_FOV_DIV_2_COS 0.999958244
    #define NEG_FOV_DIV_2_SIN -0.009138395397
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
    #define WINDOW_HEIGHT_DIV_2_WALL 640.f

    #define NUM_RAYS 1910
    #define SPEED 7.
    #define AMPL 10.
    #define TILE_SIZE_MUL_WIDTH_DIV_2 57600
    #include "engine.h"
    #include "service/map.h"
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

typedef struct {
    uint score;
    uint best_score;
} player_state_t;

typedef struct {
    int munitions;
    float dammmage;
    sfVector2f scale;
    sfVector2f pos;
    sprite_sheet_animation_t sprite_sheet;
    char *texture;
    int max_ammo;
} gun_t;

typedef struct {
    int ammo;
    float life;
    float light;
    bool light_enabled;
    my_vec_t guns;
    uint current_gun;
    bool has_key;
} player_inventory_t;

typedef struct {
    world_renderer_t renderer;
    player_inventory_t inventory;
    my_vec_t objs;
    my_vec_t players;
    sfVector2f dir;
    bool move_enabled;
} player_t;

void cast_player_rays(
    engine_t *engine,
    wolf_map_t *map,
    player_t *player
);

void init_precalculated_rays(void);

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
const gun_t *get_current_gun(player_t *player);
const gun_t *get_current_gun_from_engine(engine_t *engine);
player_t *fetch_player(engine_t *engine);
entity_t *add_state_display(
    engine_t *engine,
    scene_t *scene
);
void reset_game(engine_t *engine);

static inline sfColor get_base_color(
    raycast_result_t result,
    int light_on
)
{
    if (!light_on)
        return result.is_side_left
            ? (sfColor){0, 0, 0, 255}
            : (sfColor){5, 5, 5, 255};
    return result.is_side_left
        ? (sfColor){220, 220, 220, 255}
        : (sfColor){255, 255, 255, 255};
}

static inline sfColor apply_light_attenuation(
    sfColor color,
    int column,
    float factor
)
{
    float dist = fabsf((float) column - (WINDOW_WIDTH_DIV_2));
    float norm = dist / (WINDOW_WIDTH_DIV_2);
    float attenuation = 1.0f - factor * (norm * norm);

    if (attenuation < 0.0f)
        attenuation = 0.0f;
    color.r = (sfUint8)(color.r * attenuation);
    color.g = (sfUint8)(color.g * attenuation);
    color.b = (sfUint8)(color.b * attenuation);
    return color;
}

static inline void draw_col(
    sfSprite *spr,
    float wall_height,
    wall_renderer_t *rdr,
    int column
)
{
    sfSprite_setScale(spr, VECF(1, wall_height / 64.0f));
    sfSprite_setTextureRect(spr, rdr->rect);
    sfSprite_setPosition(spr,
        VECF(
            column,
            WINDOW_HEIGHT_DIV_2 - (wall_height * 0.5f) - rdr->top
        )
    );
    sfRenderWindow_drawSprite(rdr->window, spr, NULL);
}

static inline void render_wall_column(
    player_t *player,
    raycast_result_t result,
    float wall_height,
    int column
)
{
    wall_renderer_t *rdr = &player->renderer.wall_renderer;
    sfSprite *spr = NULL;
    sfColor baseColor;

    if (!player->inventory.light_enabled)
        return;
    baseColor = apply_light_attenuation(
        get_base_color(result, player->inventory.light_enabled),
        column, player->inventory.light
    );
    if (baseColor.r < 3)
        return;
    spr = ((sfSprite **) rdr->assets->data)[result.map_value.type - 1];
    sfSprite_setColor(spr, baseColor);
    rdr->rect.left = result.wallx;
    draw_col(spr, wall_height, rdr, column);
}


#endif
