/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "renderer.h"
#include "player.h"
#include <SFML/Graphics.h>


void init_wall_renderer(
    engine_t *engine,
    wall_renderer_t *renderer
)
{
    sfIntRect rect = {
        .height = 64,
        .width = 1,
        .top = 0,
        .left = 0
    };

    renderer->assets = get_asset(engine, "map_textures");
    renderer->rect = rect;
    renderer->spr = sfSprite_create();
    sfSprite_setTexture(renderer->spr, GET_TEXTURE(engine, brick), sfTrue);
    sfSprite_setTextureRect(renderer->spr, rect);
    renderer->wall = sfRectangleShape_create();
    renderer->window = engine->window;
}

void draw_floor_and_ceiling(wall_renderer_t *renderer)
{
    sfRectangleShape *rect = renderer->wall;
    sfVector2f size = {WINDOW_WIDTH, WINDOW_HEIGHT};

    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, VECF(0, 0));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(10, 10, 10));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
    sfRectangleShape_setPosition(
        rect, VECF(0, WINDOW_HEIGHT_DIV_2 - renderer->top));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(5, 5, 5));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
}
