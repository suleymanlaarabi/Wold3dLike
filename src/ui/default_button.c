/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include <engine/engine.h>
#include <engine/entity_utils.h>
#include "ui_features.h"

entity_t *default_button(
    entity_t *entity,
    sfVector2f pos
)
{
    set_position(entity, pos);
    add_hovered_button(entity);
    return entity;
}
