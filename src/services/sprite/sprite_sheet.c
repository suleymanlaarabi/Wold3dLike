/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "service/sprite_sheet.h"
#include <SFML/Graphics.h>
#include <sys/types.h>

void set_sprite_layout(
    sfSprite *sprite,
    sprite_sheet_t *layout,
    uint index
)
{
    uint col = index % layout->cols;
    uint row = index / layout->cols;
    sfIntRect rect = {
        .left = col * (layout->size.x + layout->padding.x),
        .top = row * (layout->size.y + layout->padding.y),
        .width = layout->size.x,
        .height = layout->size.y
    };

    sfSprite_setTextureRect(sprite, rect);
}
