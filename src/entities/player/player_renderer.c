/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include "player.h"
#include "raycast.h"
#include <SFML/Graphics.h>
#include <SFML/Window/Keyboard.h>

void init_wall_renderer(
    wall_renderer_t *renderer,
    sfRenderWindow *window
)
{
    renderer->wall = sfRectangleShape_create();
    renderer->window = window;
}

void draw_floor_and_ceiling(wall_renderer_t *renderer)
{
    sfRectangleShape *rect = renderer->wall;
    sfVector2f size = {WINDOW_WIDTH, WINDOW_HEIGHT};

    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, VECF(0, 0));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(100, 100, 100));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
    sfRectangleShape_setPosition(
        rect, VECF(0, WINDOW_HEIGHT_DIV_2 - renderer->top));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
}

void render_wall_column(
    wall_renderer_t *rdr,
    float wall_height,
    int column,
    sfColor color
)
{
    sfRectangleShape *rect = rdr->wall;
    float wall_top = WINDOW_HEIGHT_DIV_2 - (wall_height / 2.0f) - rdr->top;

    sfRectangleShape_setSize(rect, (sfVector2f){1, wall_height});
    sfRectangleShape_setPosition(rect, (sfVector2f){column, wall_top});
    sfRectangleShape_setFillColor(rect, color);
    sfRenderWindow_drawRectangleShape(rdr->window, rect, NULL);
}
