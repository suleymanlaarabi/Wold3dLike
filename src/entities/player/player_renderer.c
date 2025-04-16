/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include <SFML/Graphics.h>

void draw_floor_and_ceiling(sfRenderWindow *window)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    sfVector2f size = {WINDOW_WIDTH, WINDOW_HEIGHT / 2};

    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, (sfVector2f){0, 0});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(100, 100, 100));
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_setPosition(rect, (sfVector2f){0, WINDOW_HEIGHT / 2});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}

void render_wall_column(
    sfRenderWindow *window,
    int column,
    float wall_height,
    sfColor color
)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    float wall_top = (WINDOW_HEIGHT / 2.0f) - (wall_height / 2.0f);

    if (wall_top < 0)
        wall_top = 0;
    sfRectangleShape_setSize(rect, (sfVector2f){1, wall_height});
    sfRectangleShape_setPosition(rect, (sfVector2f){column, wall_top});
    sfRectangleShape_setFillColor(rect, color);
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}
