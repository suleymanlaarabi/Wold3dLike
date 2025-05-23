/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/


#include "engine.h"
#include "factory.h"
#include "factory_map.h"
#include "factory_entity_data.h"
#include "edit_map.h"
#include "scene.h"
#include "scene_utils.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/System/Vector2.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>

static void place_map_box(
    sfText *txt,
    const char *name,
    sfRectangleShape *shape,
    sfVector2f pos
)
{
    sfText_setString(txt, name);
    sfRectangleShape_setSize(shape, VECF(350, 70));
    sfRectangleShape_setFillColor(shape, sfWhite);
    sfRectangleShape_setPosition(shape, pos);
    sfText_setPosition(txt, VECF(110, pos.y + 10));
}

static bool place_confirm_box(
    engine_t *engine,
    sfRectangleShape *shape,
    float y
)
{
    sfVector2i mp = engine->mouse_pos;
    sfColor color = sfBlack;
    sfFloatRect rect = sfRectangleShape_getGlobalBounds(shape);

    sfRectangleShape_setSize(shape, VECF(50, 50));
    sfRectangleShape_setPosition(shape, VECF(370, y + 10));
    if (sfFloatRect_contains(&rect, mp.x, mp.y)) {
        color = (sfColor) {150, 150, 150, 255};
        if (engine->mouse_left) {
            return true;
        }
    }
    sfRectangleShape_setFillColor(shape, color);
    return false;
}

static void draw_map_entry(
    engine_t *engine,
    sfText *txt,
    sfRectangleShape *shape,
    uint idx
)
{
    char path[PATH_MAX];
    my_vec_t *maps = get_mapped_entity(engine, "list_maps")->data;
    map_file_t *array = maps->data;
    sfVector2f pos = VECF(100, 100 + idx * 95);

    place_map_box(txt, array[idx].name, shape, pos);
    sfRenderWindow_drawRectangleShape(engine->window, shape, NULL);
    sfRenderWindow_drawText(engine->window, txt, NULL);
    if (place_confirm_box(engine, shape, pos.y)) {
        sprintf(path, "./assets/maps/%s", array[idx].name);
        get_mapped_entity(engine, "map")->data = read_map(path);
    }
    sfRenderWindow_drawRectangleShape(engine->window, shape, NULL);
}

void draw_maps(engine_t *engine)
{
    sfText *txt = sfText_create();
    sfRectangleShape *shape = sfRectangleShape_create();
    my_vec_t *maps = get_mapped_entity(engine, "list_maps")->data;

    sfText_setColor(txt, sfBlack);
    sfText_setFont(txt, GET_FONT(engine, arial));
    for (uint i = 0; i < maps->length; i++) {
        draw_map_entry(engine, txt, shape, i);
    }
    sfRectangleShape_destroy(shape);
    sfText_destroy(txt);
}

void maps(engine_t *engine, scene_t *new)
{
    entity_t *entity = FACTORY(engine, new,
        factory_entity_data(new_vec(sizeof(map_file_t), 20)),
        factory_map("list_maps")
    );
    my_vec_t *maps = entity->data;

    list_maps(maps, "./assets/maps");
    add_event(new, sfKeyEscape, change_scene_event, "menu");
    new->update = (void *) draw_maps;
    entity->free_func = (void *) free_list_maps;
}
