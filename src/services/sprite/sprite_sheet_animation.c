/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "sprite_features.h"
#include <SFML/Graphics.h>

void set_entity_transition(
    entity_t *entity,
    const transition_t *transition
)
{
    sprite_sheet_animation_t *sheet = get_mapped_feature(
        entity, TILED_SPRITE
    )->data;

    sheet->transition = *transition;
    sheet->transition.elapsed_time = transition->duration;
}
