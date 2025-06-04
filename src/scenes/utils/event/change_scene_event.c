/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "hashtable.h"

void change_scene_event(engine_t *engine, char *key)
{
    engine->current_scene = GET(engine->scenes, key);
}

void change_sub_scene_event(engine_t *engine, char *key)
{
    engine->sub_scene = GET(engine->scenes, key);
}
