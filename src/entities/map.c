/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <stdlib.h>
#include <sys/types.h>
#include "map.h"
#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_entity_data.h"

static void draw_rect(
    sfRectangleShape *shape,
    sfVector2f pos,
    sfRenderWindow *window,
    int map_index
)
{
    sfRectangleShape_setPosition(shape, pos);
    if (map_index != 0)
        sfRectangleShape_setFillColor(shape, sfWhite);
    else
        sfRectangleShape_setFillColor(shape, sfBlack);
    sfRenderWindow_drawRectangleShape(window, shape, NULL);
}

static void draw_map(engine_t *engine, entity_t *entity)
{
    minimap_t *shapes = entity->data;
    player_t *player = get_mapped_entity(engine, "player")->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;
    sfVector2f pos = VECF_SPLAT(0);

    sfCircleShape_setPosition(
        shapes->circle,
        VECF(1630 + player->pos.x / 2.2, player->pos.y / 2.2)
    );
    for (int y = 0; y < map->len_y; y++) {
        pos.x = 1630;
        for (int x = 0; x < map->len_x; x++) {
            draw_rect(shapes->shape, pos, engine->window, map->map[y][x]);
            pos.x += 30;
        }
        pos.y += 30;
    }
    sfRenderWindow_drawCircleShape(engine->window, shapes->circle, NULL);
}

static void free_minimap(minimap_t *data)
{
    sfRectangleShape_destroy(data->shape);
    sfCircleShape_destroy(data->circle);
    free(data);
}

void create_minimap(
    engine_t *engine,
    scene_t *scene
)
{
    minimap_t st = {
        .circle = sfCircleShape_create(),
        .shape = sfRectangleShape_create(),
        .size = 30
    };
    minimap_t *map = ALLOC_STRUCT(st);

    sfCircleShape_setOrigin(map->circle, VECF(8. / 2, 8. / 2));
    sfRectangleShape_setSize(map->shape, VECF(map->size, map->size));
    sfCircleShape_setRadius(map->circle, 8);
    sfCircleShape_setFillColor(map->circle, sfBlue);
    FACTORY(engine, scene,
        factory_update((void *) draw_map),
        factory_entity_data(map)
    )->free_func = (void *) free_minimap;
}
