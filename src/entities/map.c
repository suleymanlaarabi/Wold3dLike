/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "map.h"
#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_update.h"
#include "factory_entity_data.h"
#include "my.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/CircleShape.h>
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>

static void draw_map(engine_t *engine, entity_t *entity)
{
    minimap_t *shapes = entity->data;
    player_t *player = get_mapped_entity(engine, "player")->data;
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;
    float size = 30;
    sfVector2f pos = {
        0,
        0
    };

    sfCircleShape_setPosition(
        shapes->circle,
        VECF(1630 + player->x / 2.2, player->y / 2.2)
    );
    for (int y = 0; y < map->len_y; y++) {
        pos.x = 1630;
        for (int x = 0; x < map->len_x; x++) {
            sfRectangleShape_setPosition(shapes->shape, pos);
            if (map->map[y][x] != 0)
                sfRectangleShape_setFillColor(shapes->shape, sfWhite);
            else
                sfRectangleShape_setFillColor(shapes->shape, sfBlack);
            sfRenderWindow_drawRectangleShape(engine->window, shapes->shape, NULL);
            pos.x += size;
        }
        pos.y += size;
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
    minimap_t *map = alloc_struct(&SIZED_PTR(((minimap_t) {
        .circle = sfCircleShape_create(),
        .shape = sfRectangleShape_create(),
        .size = 30
    })));

    sfCircleShape_setOrigin(map->circle, VECF(8. / 2, 8. / 2));
    sfRectangleShape_setSize(map->shape, VECF(map->size, map->size));
    sfCircleShape_setRadius(map->circle, 8);
    sfCircleShape_setFillColor(map->circle, sfBlue);
    FACTORY(engine, scene,
        factory_update((void *) draw_map),
        factory_entity_data(map)
    )->free_func = (void *) free_minimap;
}
