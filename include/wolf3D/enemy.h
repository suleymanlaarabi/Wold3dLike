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
    float zone_move;
    float dammage;
    wolf_obj_t *obj;
    float speed;
    float fire_rate;
    float elapsed_fire_rate;
    transition_t fire;
    transition_t walk;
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

typedef struct {
    enemy_create_t enemy;
    float duration;
    float elapsed_time;
    uint count;
} enemy_spawner_t;

static const enemy_create_t enemy1 = {
    .enemy = {
        .zone = TILE_SIZE * 6,
        .zone_move = TILE_SIZE * 15,
        .dammage = 1,
        .life = 10,
        .speed = 75,
        .fire_rate = 1,
        .elapsed_fire_rate = 1,
        .walk = {
            .duration = 0.2,
            .start = 0,
            .end = 1,
            .loop = true,
        },
        .fire = {
            .duration = 0,
            .start = 2,
            .end = 2,
            .loop = false,
        }
    },
    .texture = "ZombieSprite",
    .pos = VECF(10 * TILE_SIZE, TILE_SIZE + 32),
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
entity_t *add_enemy_spawner(
    engine_t *engine,
    scene_t *scene,
    enemy_spawner_t *spawner
);
void spawn_enemy_spawner(engine_t *engine, scene_t *new);
void destroy_enemy(
    engine_t *engine,
    my_vec_t *enemies,
    void *id,
    entity_t *entity
);
#endif
