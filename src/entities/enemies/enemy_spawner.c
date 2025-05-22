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

static void process_enemy_spawner(
    engine_t *engine,
    entity_t *entity
)
{
    enemy_spawner_t *spawner = entity->data;
    my_vec_t *enemies = fetch_enemies(engine);

    spawner->elapsed_time -= engine->delta_time;
    if (spawner->elapsed_time > 0)
        return;
    spawner->elapsed_time = spawner->duration;
    add_enemy(enemies, engine->current_scene, &spawner->enemy, engine);
}

entity_t *add_enemy_spawner(
    engine_t *engine,
    scene_t *scene,
    enemy_spawner_t *spawner
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_update(process_enemy_spawner),
        factory_entity_data(ALLOC_STRUCT(*spawner))
    );

    return entity;
}
