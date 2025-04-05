/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include <engine/engine.h>
#include "ui_features.h"

entity_t *create_scene_button(
    entity_t *entity,
    sfTexture *texture,
    const char *scene_name
)
{
    create_sprite_entity(entity, texture, NULL);
    clickable_scene(entity, scene_name);
    return entity;
}
