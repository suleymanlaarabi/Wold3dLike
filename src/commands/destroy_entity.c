/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "commands.h"

static void destroy_entity(engine_t *engine, ulong index)
{
    free_entity(my_vec_get_mut(&engine->current_scene->entities, index));
    my_vec_remove_fast(&engine->current_scene->entities, index);
}

command_t destroy_entity_command(
    uint index
)
{
    return (command_t) {
        .data = (void *) ((ulong) index),
        .func = (void *) destroy_entity
    };
}
