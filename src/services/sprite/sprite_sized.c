/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>

sfSprite *sprite_sized_by_rect(sfRectangleShape *rect)
{
    sfSprite *sprite = sfSprite_create();
    sfFloatRect bounds = sfRectangleShape_getGlobalBounds(rect);

    sfSprite_setPosition(sprite, sfRectangleShape_getPosition(rect));
    sfSprite_setTextureRect(sprite, (sfIntRect) {
        .width = bounds.width,
        .height = bounds.height,
        .top = bounds.top,
        .left = bounds.left
    });
    return sprite;
}
