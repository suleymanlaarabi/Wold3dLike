/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "service/sprite_sheet.h"
#include "engine.h"
#include <SFML/Graphics/Sprite.h>
#include <sys/types.h>

void set_sprite_layout(
    sfSprite *sprite,
    sprite_sheet_t *layout,
    uint index
)
{
    int top = 0;
    int left = index * layout->size.x;
    sfIntRect rect = {
        .left = left,
        .top = top,
        .height = layout->size.y,
        .width = layout->size.x
    };

    sfSprite_setOrigin(sprite, VECF(0, 0));
    sfSprite_setTextureRect(sprite, rect);
}
