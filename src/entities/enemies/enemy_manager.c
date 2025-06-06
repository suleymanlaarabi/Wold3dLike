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
#include <SFML/Graphics.h>

static bool handle_enemy_fire(
    enemy_t *data,
    engine_t *engine,
    player_t *player,
    sprite_sheet_animation_t *atlas
)
{
    data->elapsed_fire_rate -= engine->delta_time;
    if (data->elapsed_fire_rate <= 0) {
        player->inventory.life -= data->dammage;
        data->elapsed_fire_rate = data->fire_rate;
        if (player->inventory.life <= 0) {
            SET_SCENE(engine, game_over);
            return true;
        }
    }
    atlas->transition = data->fire;
    return false;
}

static bool handle_enemy_zone(
    wolf_obj_t *enemy,
    enemy_t *data,
    sfVector2f dir,
    float delta_time
)
{
    if (enemy->dist <= data->zone_move) {
        if (enemy->dist >= data->zone) {
            enemy->pos.x -= (dir.x * data->speed) * delta_time;
            enemy->pos.y -= (dir.y * data->speed) * delta_time;
            return true;
        }
        return false;
    }
    return true;
}

static bool update_enemy(
    engine_t *engine,
    wolf_obj_t *enemy,
    player_t *player
)
{
    entity_t *entity = my_vec_get_mut(
        &engine->current_scene->entities, enemy->entity);
    enemy_t *data = entity->data;
    sfVector2f dir = normalize_vector(
        subtraction_by_vector(enemy->pos, player->renderer.camera.pos));
    sprite_sheet_animation_t *atlas = get_mapped_feature(
        entity, TILED_SPRITE)->data;

    atlas->transition.start = data->walk.start;
    atlas->transition.end = data->walk.end;
    atlas->transition.duration = data->walk.duration;
    atlas->transition.loop = true;
    if (enemy->dist <= 10.)
        SET_SCENE(engine, game_over);
    if (handle_enemy_zone(enemy, data, dir, engine->delta_time))
        return true;
    if (handle_enemy_fire(data, engine, player, atlas)) {
        return false;
    }
    set_sprite_layout(entity->element.sprite,
        &atlas->layout, data->fire.start);
    return true;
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
        if (!array[i].enabled)
            continue;
        if (!update_enemy(engine, &array[i], player)) {
            break;
        }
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
        factory_entity_data(new_vec(sizeof(wolf_obj_t), 200))
    );

    entity->free_func = (void *) free_enemies_alloc;
    return entity;
}
