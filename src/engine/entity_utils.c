/*
** EPITECH PROJECT, 2025
** wolf
** File description:
** source file
*/

#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/System.h>
#include <SFML/System/Vector2.h>
#include "engine.h"

entity_t *set_position(entity_t *entity, sfVector2f pos)
{
    sfSprite_setPosition(entity->element.sprite, pos);
    return entity;
}

entity_t *set_origin(entity_t *entity)
{
    sfIntRect sprite_rect = sfSprite_getTextureRect(entity->element.sprite);

    sfSprite_setOrigin(entity->element.sprite, (sfVector2f){(float)sprite_rect.width / 2,
        (float)sprite_rect.height / 2});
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
