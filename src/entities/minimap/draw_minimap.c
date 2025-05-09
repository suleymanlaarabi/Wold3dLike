/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "my_math.h"
#include <SFML/Graphics/Color.h>

static void draw_rect(
    minimap_t *st,
    sfVector2f pos,
    sfRenderWindow *window,
    int map_index
)
{
    sfColor color = sfWhite;

    color.a = st->opacity;
    if (map_index != 0) {
        sfRectangleShape_setPosition(st->shape, pos);
        sfRectangleShape_setFillColor(st->shape, color);
        sfRenderWindow_drawRectangleShape(window, st->shape, NULL);
    }
}

static void draw_minimap_background(minimap_t *shapes, sfRenderWindow *window)
{
    sfColor black = sfBlack;

    black.a = shapes->opacity;
    sfRectangleShape_setSize(shapes->shape, minimap_size);
    sfRectangleShape_setFillColor(shapes->shape, black);
    sfRectangleShape_setPosition(shapes->shape, minimap_pos);
    sfRenderWindow_drawRectangleShape(window, shapes->shape, NULL);
}

static map_dimensions_t calculate_dimensions(
    player_t *player,
    wolf_map_t *map
)
{
    const float inv_cell = 1.0f / WORLD_CELL_SIZE;
    map_dimensions_t d;

    d.radius = 25;
    d.player_x = (player->renderer.camera.pos.x * inv_cell);
    d.player_y = (player->renderer.camera.pos.y * inv_cell);
    d.min_x = MAX(d.player_x - d.radius, 0);
    d.max_x = MIN(d.player_x + d.radius, map->len_x - 1);
    d.min_y = MAX(d.player_y - d.radius, 0);
    d.max_y = MIN(d.player_y + d.radius, map->len_y - 1);
    d.display_len_x = d.max_x - d.min_x + 1;
    d.display_len_y = d.max_y - d.min_y + 1;
    d.size = MINIMAP_PIXEL_SIZE / MAX(d.display_len_x, d.display_len_y);
    d.player_fx = player->renderer.camera.pos.x * inv_cell;
    d.player_fy = player->renderer.camera.pos.y * inv_cell;
    return d;
}

static void draw_minimap_tiles(draw_context_t *ctx)
{
    const map_dimensions_t *d = &ctx->dim;

    sfRectangleShape_setSize(ctx->shapes->shape, VECF(d->size, d->size));
    ctx->shapes->size = d->size;
    for (int y = d->min_y; y <= d->max_y; y++) {
        for (int x = d->min_x; x <= d->max_x; x++) {
            draw_rect(
                ctx->shapes,
                VECF(
                    MINIMAP_POS_X + (x - d->min_x) * d->size,
                    MINIMAP_POS_Y + (y - d->min_y) * d->size
                ),
                ctx->window,
                ctx->map->map[y][x].type
            );
        }
    }
}

static sfVector2f calculate_player_pos(const map_dimensions_t *d)
{
    float rel_x = (d->player_fx - d->min_x) * d->size;
    float rel_y = (d->player_fy - d->min_y) * d->size;

    return VECF(MINIMAP_POS_X + rel_x, MINIMAP_POS_Y + rel_y);
}

void draw_map(engine_t *engine, entity_t *entity)
{
    minimap_t *shapes = entity->data;
    player_t *player = get_mapped_entity(engine, "player")->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;
    map_dimensions_t dim = calculate_dimensions(player, map);
    sfVector2f player_pos = calculate_player_pos(&dim);
    draw_context_t ctx = {
        .shapes = shapes,
        .window = engine->window,
        .map = map,
        .dim = dim
    };

    draw_minimap_background(shapes, engine->window);
    draw_minimap_tiles(&ctx);
    sfCircleShape_setPosition(shapes->circle, player_pos);
    sfRenderWindow_drawCircleShape(engine->window, shapes->circle, NULL);
}
