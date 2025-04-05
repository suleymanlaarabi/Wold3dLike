/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** source file
*/

#include <engine/engine.h>

entity_t *create_sprite_entity(
    entity_t *entity,
    sfTexture *texture,
    entity_update_t update
)
{
    create_entity(entity, update);
    entity->type = ENTITY_SPRITE;
    entity->element.sprite = sfSprite_create();
    sfSprite_setTexture(entity->element.sprite, texture, sfTrue);
    return entity;
}
