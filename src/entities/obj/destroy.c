/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "commands.h"
#include "obj.h"

void destroy_obj(
    engine_t *engine,
    my_vec_t *objs,
    void *id,
    entity_t *entity
)
{
    command_t cmd;
    int idx = retreive_obj_from_id(objs, (uint) ((ulong) id));

    if (idx == -1)
        return;
    cmd = destroy_entity_command(
        my_vec_index(&engine->current_scene->entities, entity)
    );
    sfSprite_destroy(((wolf_obj_t *) my_vec_get(objs, idx))->spr);
    my_vec_remove_fast(objs, idx);
    my_vec_push(&engine->commands_pool, &cmd);
}
