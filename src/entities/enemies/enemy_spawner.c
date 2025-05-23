/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "enemy.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_entity_data.h"
#include "player.h"

void handle_no_enemies_and_spawners(engine_t *engine)
{
    SET_SCENE(engine, menu);
    reset_game(engine);
}

static int handle_spawner_count_zero(
    engine_t *engine,
    entity_t *entity,
    enemy_spawner_t *spawner
)
{
    if (spawner->count <= 0) {
        my_vec_remove_fastp(&engine->current_scene->entities, entity);
        return 1;
    }
    return 0;
}

static int handle_elapsed_time(enemy_spawner_t *spawner, float delta_time)
{
    spawner->elapsed_time -= delta_time;
    if (spawner->elapsed_time > 0)
        return 1;
    return 0;
}

static void handle_spawner_decrement(
    engine_t *engine,
    entity_t *entity,
    enemy_spawner_t *spawner
)
{
    spawner->count -= 1;
    if (spawner->count <= 0) {
        (*spawner->spawner_num) -= 1;
        my_vec_remove_fastp(&engine->current_scene->entities, entity);
    }
}

static void process_enemy_spawner(
    engine_t *engine,
    entity_t *entity
)
{
    enemy_spawner_t *spawner = entity->data;
    my_vec_t *enemies = fetch_enemies(engine);

    if (enemies->length <= 0 && (*spawner->spawner_num) <= 0) {
        handle_no_enemies_and_spawners(engine);
    }
    if (handle_spawner_count_zero(engine, entity, spawner))
        return;
    if (handle_elapsed_time(spawner, engine->delta_time))
        return;
    handle_spawner_decrement(engine, entity, spawner);
    spawner->elapsed_time = spawner->duration;
    add_enemy(enemies, engine->current_scene, &spawner->enemy, engine);
}

entity_t *add_enemy_spawner(
    engine_t *engine,
    scene_t *scene,
    enemy_spawner_t *spawner
)
{
    static int count = 0;
    entity_t *entity = FACTORY(engine, scene,
        factory_update(process_enemy_spawner),
        factory_entity_data(ALLOC_STRUCT(*spawner))
    );

    spawner = entity->data;
    spawner->spawner_num = &count;
    count += 1;
    return entity;
}
