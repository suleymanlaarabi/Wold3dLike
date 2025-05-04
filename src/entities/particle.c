/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "factory_sprite.h"
#include "factory_tiles_animation.h"

entity_t *particle_entity(
    engine_t *engine,
    scene_t *scene,
    const char *key,
    sprite_sheet_animation_t *sheet
)
{
    entity_t *entity = FACTORY(engine, scene,
        factory_sprite(key),
        factory_tiles_animation(sheet)
    );

    return entity;
}
