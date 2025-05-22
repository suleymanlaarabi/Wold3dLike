/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "renderer.h"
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
