/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_entity_data.h"



void create_subscene_while(
    engine_t *engine,
    scene_t *scene,
    bool *condition
)
{
    FACTORY(engine, scene,
        factory_entity_data(condition)
    );
}
