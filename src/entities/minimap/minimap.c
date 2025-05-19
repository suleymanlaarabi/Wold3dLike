/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <SFML/Graphics/Types.h>
#include <stdlib.h>
#include <sys/types.h>
#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_entity_data.h"
#include "factory_update.h"
#include "factory_map.h"

static void minimap_update(engine_t *engine, entity_t *entity)
{
    minimap_t *shapes = entity->data;

    if (!shapes->state)
        return;
    draw_map(engine, entity);
}

static void free_minimap(minimap_t *data)
{
    sfRectangleShape_destroy(data->shape);
    sfCircleShape_destroy(data->circle);
    free(data);
}

static void toggle_minimap(engine_t *engine)
{
    minimap_t *st = get_mapped_entity(engine, "minimap")->data;

    st->state = !st->state;
}

static void change_opacity_minimap(engine_t *engine)
{
    minimap_t *st = get_mapped_entity(engine, "minimap")->data;

    st->opacity -= 25;
}

void create_minimap(
    engine_t *engine,
    scene_t *scene
)
{
    minimap_t st = {
        .circle = sfCircleShape_create(),
        .shape = sfRectangleShape_create(),
        .size = 30,
        .state = true,
        .opacity = 255.
    };
    minimap_t *map = ALLOC_STRUCT(st);

    add_event(scene, sfKeyJ, toggle_minimap, NULL);
    add_event(scene, sfKeyO, change_opacity_minimap, NULL);
    sfCircleShape_setRadius(map->circle, 8);
    sfCircleShape_setOrigin(map->circle, VECF(8., 8.));
    sfCircleShape_setFillColor(map->circle, sfBlue);
    FACTORY(engine, scene,
        factory_update(minimap_update),
        factory_entity_data(map),
        factory_map("minimap")
    )->free_func = (void *) free_minimap;
}
