/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"

void process_commands(
    engine_t *engine
)
{
    command_t *commands = engine->commands_pool.data;
    uint len = engine->commands_pool.length;

    for (uint i = 0; i < len; i++) {
        commands[i].func(engine, commands[i].data);
    }
    engine->commands_pool.length = 0;
}
