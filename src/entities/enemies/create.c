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

void add_enemy(
    my_vec_t *list,
    scene_t *scene,
    const enemy_create_t *creator,
    engine_t *engine
)
{
    entity_t *entity = create_entity(my_vec_emplace(&scene->entities), NULL);
    wolf_obj_t *obj = my_vec_emplace(list);

    obj->entity = entity;
    entity->element.sprite = sfSprite_create();
    entity->type = ENTITY_NONE;
    entity->data = ALLOC_STRUCT(creator->enemy);
    sfSprite_setTexture(entity->element.sprite,
        GET(engine->asset_server.textures, creator->texture),
        sfTrue
    );
    obj->spr = entity->element.sprite;
    obj->pos = creator->pos;
    obj->scale = 5;
    obj->y -= 0;
    add_tiled_animation_feature(entity, &creator->animation);
}
