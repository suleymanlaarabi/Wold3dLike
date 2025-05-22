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
#include <stdio.h>
#include <sys/types.h>
#include "player.h"

static void enemy_hit(engine_t *engine, entity_t *entity, void *id)
{
    player_state_t *state = get_asset(engine, "state");
    enemy_t *data = entity->data;
    my_vec_t *enemies = fetch_enemies(engine);
    wolf_obj_t *array = enemies->data;
    const gun_t *gun = get_current_gun(fetch_player(engine));

    data->life -= gun->dammmage;
    if (data->life > 0)
        return;
    state->score += 1;
    for (uint i = 0; i < enemies->length; i++) {
        if (array[i].id == (uint)((ulong) id)) {
            my_vec_remove_fast(enemies, i);
        }
    }
    my_vec_remove_fastp(&engine->current_scene->entities, entity);
}

void add_enemy(
    my_vec_t *list,
    scene_t *scene,
    const enemy_create_t *creator,
    engine_t *engine
)
{
    entity_t *entity = create_entity(my_vec_emplace(&scene->entities), NULL);
    wolf_obj_t *obj = my_vec_emplace(list);

    obj->id = list->length;
    obj->entity = entity;
    entity->element.sprite = sfSprite_create();
    entity->type = ENTITY_NONE;
    entity->data = ALLOC_STRUCT(creator->enemy);
    ((enemy_t *) entity->data)->obj = obj;
    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, creator->texture),
        sfTrue
    );
    add_clickable(entity, (void *) enemy_hit, (void *) (ulong) obj->id);
    obj->spr = entity->element.sprite;
    obj->pos = creator->pos;
    obj->scale = 8;
    obj->y = -400;
    add_tiled_animation_feature(entity, &creator->animation);
}
