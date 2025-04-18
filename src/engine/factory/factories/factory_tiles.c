/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "factory.h"
#include "my.h"
#include "sprite_features.h"

static void func_factory_tiles_animation(
    NOUSED engine_t *engine,
    entity_t *entity,
    sprite_sheet_animation_t *sheet
)
{
    add_tiled_animation_feature(entity, sheet);
}

entity_factory_t factory_tiles_animation(sprite_sheet_animation_t *sheet)
{
    sheet->transition.elapsed_time = sheet->transition.duration;
    return (entity_factory_t) {
        .func = (void *) func_factory_tiles_animation,
        .data = sheet
    };
}
