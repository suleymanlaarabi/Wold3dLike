/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "enemy.h"
#include "engine.h"
#include "sprite_features.h"
#include "vec.h"
#include "obj.h"
#include "features/ui_features.h"
#include <SFML/Graphics.h>
#include <sys/types.h>
#include <time.h>
#include "commands.h"
#include "player.h"

void destroy_enemy(
    engine_t *engine,
    my_vec_t *enemies,
    void *id,
    entity_t *entity
)
{
    command_t cmd;
    int idx = retreive_obj_from_id(enemies, (uint) ((ulong) id));

    if (idx == -1 || ((uint) idx) >= enemies->length)
        return;
    cmd = destroy_entity_command(
        my_vec_index(&engine->current_scene->entities, entity)
    );
    sfSprite_destroy(((wolf_obj_t *) my_vec_get(enemies, idx))->spr);
    my_vec_remove_fast(enemies, idx);
    my_vec_push(&engine->commands_pool, &cmd);
}

static void enemy_hit(engine_t *engine, entity_t *entity, void *id)
{
    player_state_t *state = get_asset(engine, "state");
    enemy_t *data = entity->data;
    my_vec_t *enemies = fetch_enemies(engine);
    const gun_t *gun = get_current_gun(fetch_player(engine));

    if (gun->munitions <= 0)
        return;
    data->life -= gun->dammmage;
    if (data->life > 0)
        return;
    state->score += 1;
    destroy_enemy(engine, enemies, id, entity);
}

void add_enemy(
    my_vec_t *list,
    scene_t *scene,
    const enemy_create_t *creator,
    engine_t *engine
)
{
    static uint id = 0;
    entity_t *entity = create_entity(my_vec_emplace(&scene->entities), NULL);
    wolf_obj_t *obj = my_vec_emplace(list);

    id += 1;
    entity->element.sprite = sfSprite_create();
    entity->type = ENTITY_NONE;
    entity->data = ALLOC_STRUCT(creator->enemy);
    entity->free_func = free;
    ((enemy_t *) entity->data)->obj = obj;
    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, creator->texture), sfTrue);
    add_clickable(entity, (void *) enemy_hit, (void *) (ulong) id);
    *obj = (wolf_obj_t) { .spr = entity->element.sprite,
        .pos = creator->pos,
        .scale = 8, .y = -400, .id = id,
        .entity = my_vec_index(&scene->entities, entity),
        .interaction_func = NULL,
    };
    add_tiled_animation_feature(entity, &creator->animation);
}
