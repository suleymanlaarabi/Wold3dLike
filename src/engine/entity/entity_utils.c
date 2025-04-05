/*
** EPITECH PROJECT, 2024
** wolf
** File description:
** source file
*/

#include <SFML/System.h>
#include <engine/engine.h>

entity_t *set_position(entity_t *entity, sfVector2f pos)
{
    sfSprite_setPosition(entity->element.sprite, pos);
    return entity;
}

entity_t *set_scale(entity_t *entity, sfVector2f scale)
{
    sfSprite_setScale(entity->element.sprite, scale);
    return entity;
}

entity_t *set_pos_sca(
    entity_t *entity,
    sfVector2f position,
    sfVector2f scale
)
{
    sfSprite_setScale(entity->element.sprite, scale);
    sfSprite_setPosition(entity->element.sprite, position);
    return entity;
}
