/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"

void menu(engine_t *engine, scene_t *new)
{
    create_background_entity(new, GET_TEXTURE(engine, Background));
    create_button_entity(new, GET_TEXTURE(engine, StartButton));
}
