/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_ENEMY_H_
    #define __WOLF_ENEMY_H_
    #include "engine.h"
    #include "obj.h"
    #include "service/map.h"
    #include "sprite_features.h"

typedef struct {
    float life;
    float zone;
    float dammage;
    wolf_obj_t *obj;
    float speed;
} enemy_t;

typedef struct {
    char *texture;
    sfVector2f pos;
    sprite_sheet_animation_t animation;
    enemy_t enemy;
} enemy_create_t;

void add_enemy(
    my_vec_t *list,
    scene_t *scene,
    const enemy_create_t *creator,
    engine_t *engine
);

static const enemy_create_t enemy1 = {
    .enemy = {
        .zone = TILE_SIZE * 7,
        .dammage = 10,
        .life = 100,
        .speed = 75
    },
    .texture = "ZombieSprite",
    .pos = VECF_SPLAT(140),
    .animation = {
        .transition = {
            .duration = 0.2,
            .start = 0,
            .end = 1,
            .loop = true,
        },
        .layout = {
            .size = {.x = 160, .y = 160},
            .cols = 7,
            .rows = 1,
            .padding = {0}
        },
        .index = 0
    }
};

entity_t *add_enemy_manager(
    engine_t *engine,
    scene_t *new
);
my_vec_t *fetch_enemies(engine_t *engine);

#endif
