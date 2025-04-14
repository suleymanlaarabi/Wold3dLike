/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"

void game(engine_t *engine, scene_t *new)
{
    FACTORY(engine, new,
        factory_sprite("gun")
    );
}
