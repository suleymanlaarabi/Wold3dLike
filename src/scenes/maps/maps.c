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
#include "map.h"
#include "scene.h"
#include "scene_utils.h"
#include "vec.h"
#include <SFML/Graphics/RectangleShape.h>
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Text.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <stdlib.h>

void draw_maps(engine_t *engine)
{
    sfText *txt = sfText_create();
    sfRectangleShape *shape = sfRectangleShape_create();
    my_vec_t *maps = get_mapped_entity(engine, "list_maps")->data;
    map_file_t *array = maps->data;
    sfVector2f pos = VECF_SPLAT(100);

    sfRectangleShape_setSize(shape, VECF(350, 70));
    sfRectangleShape_setFillColor(shape, sfWhite);
    sfText_setColor(txt, sfBlack);
    sfText_setFont(txt, GET_FONT(engine, arial));
    for (uint i = 0; i < maps->length; i++) {
        sfText_setString(txt, array[i].name);
        sfRectangleShape_setPosition(shape, pos);
        sfText_setPosition(txt, VECF(110, pos.y + 10));
        sfRenderWindow_drawRectangleShape(engine->window, shape, NULL);
        sfRenderWindow_drawText(engine->window, txt, NULL);
        pos.y += 95;
    }
    sfRectangleShape_destroy(shape);
    sfText_destroy(txt);
}

static void free_list_maps(my_vec_t *maps)
{
    map_file_t *array = maps->data;

    for (uint i = 0; i < maps->length; i++) {
        if (array[i].map->name)
            free(array[i].map->name);
        if (array[i].name)
            free(array[i].name);
        free_wolf_map(array[i].map);
    }
    my_vec_free_allocated(maps);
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
