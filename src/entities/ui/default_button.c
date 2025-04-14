/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include "engine.h"
#include "entity_utils.h"
#include "features/ui_features.h"

entity_t *default_button(
    entity_t *entity,
    sfVector2f pos
)
{
    set_position(entity, pos);
    add_hovered_button(entity);
    return entity;
}
