/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "enemy.h"
#include "player.h"
#include "factory_entity_data.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_map.h"
#include "vectors.h"
#include <SFML/System/Vector2.h>
#include <stdio.h>

static void update_enemy(
    engine_t *engine,
    wolf_obj_t *enemy,
    player_t *player
)
{
    enemy_t *data = enemy->entity->data;
    sfVector2f dir = normalize_vector(
        subtraction_by_vector(enemy->pos, player->renderer.camera.pos)
    );

    if (enemy->dist <= data->zone) {
        enemy->pos.x -= (dir.x * data->speed) * engine->delta_time;
        enemy->pos.y -= (dir.y * data->speed) * engine->delta_time;
    }
}

static void update_enemy_managers(
    engine_t *engine,
    entity_t *entity
)
{
    player_t *player = fetch_player(engine);
    my_vec_t *enemies = entity->data;
    wolf_obj_t *array = enemies->data;

    for (uint i = 0; i < enemies->length; i++) {
        update_enemy(engine, &array[i], player);
    }
}

entity_t *add_enemy_manager(
    engine_t *engine,
    scene_t *new
)
{
    entity_t *entity = FACTORY(engine, new,
        factory_update(update_enemy_managers),
        factory_map("enemies"),
        factory_entity_data(new_vec(sizeof(wolf_obj_t), 20))
    );

    return entity;
}
