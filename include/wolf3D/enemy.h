/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_ENEMY_H_
    #define __WOLF_ENEMY_H_
    #include "engine.h"
    #include "player.h"
    #include "sprite_features.h"

typedef struct {
    float life;
    float attack_range;
    float dammage;
} enemy_t;

typedef struct {
    char *texture;
    sfVector2f pos;
    sprite_sheet_animation_t animation;
    enemy_t enemy;
} enemy_create_t;

void add_enemy(
    player_t *player,
    scene_t *scene,
    const enemy_create_t *creator,
    engine_t *engine
);

static const enemy_create_t enemy1 = {
    .enemy = {
        .attack_range = 10,
        .dammage = 10,
        .life = 100
    },
    .texture = "pistole",
    .pos = VECF_SPLAT(140),
    .animation = {
        .transition = {
            .duration = 0.05,
            .start = 0,
            .end = 4,
            .loop = true,
        },
        .layout = {
            .size = {.x = 192, .y = 192},
            .cols = 6,
            .rows = 1,
            .padding = {0}
        },
        .index = 0
    }
};

#endif
