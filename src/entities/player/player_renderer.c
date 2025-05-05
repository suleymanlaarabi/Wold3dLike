/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "player.h"
#include "raycast.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Color.h>
#include <SFML/Graphics/Rect.h>
#include <SFML/Graphics/RenderStates.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/Window/Keyboard.h>
#include <stdio.h>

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
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(100, 100, 100));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
    sfRectangleShape_setPosition(
        rect, VECF(0, WINDOW_HEIGHT_DIV_2 - renderer->top));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
}

void render_wall_column(
    wall_renderer_t *rdr,
    raycast_result_t result,
    float wall_height,
    int column
)
{
    float wall_top = WINDOW_HEIGHT_DIV_2 - (wall_height / 2.0f) - rdr->top;
    sfColor color = {0};

    if (result.is_side_left) {
        color = (sfColor) {190, 190, 190, 255};
    } else {
        color = (sfColor) {255, 255, 255, 255};
    }
    rdr->rect.left = result.wallx;
    sfSprite_setColor(rdr->spr, color);
    sfSprite_setScale(rdr->spr, VECF(1, wall_height / 64));
    sfSprite_setTextureRect(rdr->spr, rdr->rect);
    sfSprite_setPosition(rdr->spr, VECF(column, wall_top));
    sfRenderWindow_drawSprite(rdr->window, rdr->spr, NULL);
}
