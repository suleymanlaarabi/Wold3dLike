/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Rect.h>

sfSprite *sprite_sized_by_rect(sfRectangleShape *rect)
{
    sfSprite *sprite = sfSprite_create();
    sfFloatRect bounds = sfRectangleShape_getGlobalBounds(rect);
    sfIntRect sprite_rect = {
        bounds.left,
        bounds.top,
        bounds.width,
        bounds.height,
    };

    sfSprite_setPosition(sprite, sfRectangleShape_getPosition(rect));
    sfSprite_setTextureRect(sprite, sprite_rect);
    return sprite;
}
