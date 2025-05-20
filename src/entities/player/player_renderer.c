/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include "renderer.h"
#include "player.h"
#include "raycast.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <math.h>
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
    sfVector2f size = {WINDOW_WIDTH, WINDOW_HEIGHT * 6};

    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, VECF(0, 0));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(100, 100, 100));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
    sfRectangleShape_setPosition(
        rect, VECF(0, WINDOW_HEIGHT_DIV_2 - renderer->top));
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(renderer->window, rect, NULL);
}

static __inline__ sfColor get_base_color(
    raycast_result_t result,
    int light_on
)
{
    if (!light_on)
        return result.is_side_left
            ? (sfColor){25, 25, 25, 255}
            : (sfColor){35, 35, 35, 255};
    return result.is_side_left
        ? (sfColor){220, 220, 220, 255}
        : (sfColor){255, 255, 255, 255};
}

static __inline__ sfColor apply_light_attenuation(
    sfColor color,
    int column,
    float factor
)
{
    float dist = fabsf((float) column - (WINDOW_WIDTH_DIV_2));
    float norm = dist / (WINDOW_WIDTH_DIV_2);
    float attenuation = 1.0f - factor * (norm * norm);

    if (attenuation < 0.0f)
        attenuation = 0.0f;
    color.r = (sfUint8)(color.r * attenuation);
    color.g = (sfUint8)(color.g * attenuation);
    color.b = (sfUint8)(color.b * attenuation);
    return color;
}

void render_wall_column(
    player_t *player,
    raycast_result_t result,
    float wall_height,
    int column
)
{
    wall_renderer_t *rdr = &player->renderer.wall_renderer;
    sfSprite *spr = *(sfSprite **) my_vec_get(rdr->assets,
        result.map_value.type - 1);
    sfColor baseColor = get_base_color(result,
        player->inventory.light_enabled);

    if (player->inventory.light_enabled)
        baseColor = apply_light_attenuation(
            baseColor, column, player->inventory.light);
    sfSprite_setColor(spr, baseColor);
    rdr->rect.left = result.wallx;
    sfSprite_setScale(spr, VECF(1, wall_height / 64.0f));
    sfSprite_setTextureRect(spr, rdr->rect);
    sfSprite_setPosition(spr, VECF(column,
        WINDOW_HEIGHT_DIV_2 - (wall_height * 0.5f) - rdr->top));
    sfRenderWindow_drawSprite(rdr->window, spr, NULL);
}
