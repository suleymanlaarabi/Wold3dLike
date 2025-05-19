/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_SPRITE_SHEET_H__
    #define __WOLF_SPRITE_SHEET_H__
    #include <SFML/Graphics.h>
    #include <sys/types.h>
    #include <SFML/System.h>

typedef struct {
    uint cols;
    uint rows;
    sfVector2f size;
    sfVector2f padding;
} sprite_sheet_t;

void set_sprite_layout(
    sfSprite *sprite,
    sprite_sheet_t *layout,
    uint index
);
sfSprite *sprite_sized_by_rect(sfRectangleShape *rect);

#endif
