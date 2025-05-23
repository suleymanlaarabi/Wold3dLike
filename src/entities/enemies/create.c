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
#include <sys/types.h>
#include <time.h>
#include "commands.h"
#include "player.h"

int retreive_obj_from_id(my_vec_t *objs, uint id)
{
    int len = (int) objs->length;
    wolf_obj_t *array = objs->data;

    for (int i = 0; i < len; i++) {
        if (array[i].id == (uint)((ulong) id)) {
            return i;
        }
    }
    return false;
}

static void enemy_hit(engine_t *engine, entity_t *entity, void *id)
{
    player_state_t *state = get_asset(engine, "state");
    enemy_t *data = entity->data;
    my_vec_t *enemies = fetch_enemies(engine);
    int obj = -1;
    const gun_t *gun = get_current_gun(fetch_player(engine));
    command_t cmd = destroy_entity_command(
        my_vec_index(&engine->current_scene->entities, entity));

    data->life -= gun->dammmage;
    if (data->life > 0)
        return;
    state->score += 1;
    obj = retreive_obj_from_id(enemies, (uint) ((ulong) id));
    if (obj != -1) {
        my_vec_remove_fast(enemies, obj);
        my_vec_push(&engine->commands_pool, &cmd);
    }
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

    obj->id = ++id;
    obj->entity = entity;
    entity->element.sprite = sfSprite_create();
    entity->type = ENTITY_NONE;
    entity->data = ALLOC_STRUCT(creator->enemy);
    entity->free_func = free;
    ((enemy_t *) entity->data)->obj = obj;
    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, creator->texture),
        sfTrue);
    add_clickable(entity, (void *) enemy_hit, (void *) (ulong) obj->id);
    obj->spr = entity->element.sprite;
    obj->pos = creator->pos;
    obj->scale = 8;
    obj->y = -400;
    add_tiled_animation_feature(entity, &creator->animation);
}
