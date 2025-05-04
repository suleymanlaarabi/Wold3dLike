/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "factory.h"
#include "factory_click.h"
#include "factory_entity_data.h"
#include "factory_hover.h"
#include "factory_position.h"
#include "factory_sprite.h"
#include "factory_update.h"
#include "map.h"
#include "my.h"
#include "scene.h"
#include "scene_utils.h"
#include <SFML/Graphics.h>
#include <linux/limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    float cell_size;
    sfRectangleShape *shape;
    bool erase;
} editmap_state_t;

static void free_editmap(editmap_state_t *map)
{
    sfRectangleShape_destroy(map->shape);
    free(map);
}

static editmap_state_t *init_map_state()
{
    editmap_state_t state = {
        .cell_size = 50,
        .shape = sfRectangleShape_create(),
        .erase = false
    };

    sfRectangleShape_setSize(state.shape, VECF_SPLAT(state.cell_size));
    sfRectangleShape_setFillColor(state.shape, sfBlack);
    sfRectangleShape_setOutlineThickness(state.shape, 3);
    sfRectangleShape_setOutlineColor(state.shape, sfWhite);
    return ALLOC_STRUCT(state);
}

#define COLOR_RGB(rc, gc, bc) ((sfColor) {.a = 255, .r = rc, .g = gc, .b = bc})

static const sfColor index_colors[3] = {
    COLOR_RGB(0, 0, 0),
    COLOR_RGB(255, 255, 255),
    COLOR_RGB(255, 0, 0)
};

static void draw_map_edit(engine_t *engine, entity_t *entity)
{
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;
    editmap_state_t *map = entity->data;
    int **map_array = cur_map->map;
    float posy = 200;
    float posx = 200;
    sfVector2i mouse_in_array = {
        .x = (int) (engine->mouse_pos.x - (posx + map->cell_size)) / map->cell_size,
        .y = (int) (engine->mouse_pos.y - posy) / map->cell_size
    };
    bool is_mouse_hovered = 0;
    int case_value = 0;

    if (mouse_in_array.y < cur_map->len_y && mouse_in_array.y >= 0) {
        if (mouse_in_array.x < cur_map->len_x && mouse_in_array.x >= 0) {
            case_value = map_array[mouse_in_array.y][mouse_in_array.x];
            is_mouse_hovered = 1;
            if (sfMouse_isButtonPressed(sfMouseLeft)) {
                map_array[mouse_in_array.y][mouse_in_array.x] = map->erase ? 0 : 2;
                case_value = 2;
            } else if (case_value != 2) {
                map_array[mouse_in_array.y][mouse_in_array.x] = 1;
                case_value = 1;
            }
        }
    }
    for (int y = 0; y < cur_map->len_y; y++) {
        for (int x = 0; x < cur_map->len_x; x++) {
            posx += map->cell_size;
            sfRectangleShape_setFillColor(map->shape, index_colors[map_array[y][x]]);
            sfRectangleShape_setPosition(map->shape, VECF(posx, posy));
            sfRenderWindow_drawRectangleShape(engine->window, map->shape, NULL);
        }
        posx = 200;
        posy += map->cell_size;
    }
    if (is_mouse_hovered && case_value != 2) {
        map_array[mouse_in_array.y][mouse_in_array.x] = 0;
    }
}

static void clear_editmap(
    NOUSED engine_t *engine,
    NOUSED entity_t *entity
)
{
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;

    for (int y = 0; y < cur_map->len_y; y++) {
        for (int x = 0; x < cur_map->len_x; x++) {
            cur_map->map[y][x] = 0;
        }
    }
}

static void save_editmap(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    textbox_t *tb = get_mapped_entity(engine, "map_name")->data;
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;
    char path[PATH_MAX];

    sprintf(path, "./assets/maps/%s.wtf", tb->input);
    save_map(path, cur_map);
}

static void toggle_erase_mode(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->erase = !state->erase;
}

static void increase_size(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    for (int i = 0; i < map->len_y; i++) {
        free(map->map[i]);
    }
    free(map->map);
    map->len_y += 1;
    map->len_x += 1;
    map->map = malloc(sizeof(int *) * map->len_y);
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = calloc(map->len_x, sizeof(int));
    }
}

static void reduce_size(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    map->len_y -= 1;
}

void editmap(engine_t *engine, scene_t *new)
{
    entity_t *entity = FACTORY(engine, new,
        factory_update(draw_map_edit),
        factory_entity_data(init_map_state())
    );

    map_entity(engine, entity, "editmap");
    entity->free_func = (void *) free_editmap;
    add_event(new, sfKeyEscape, (void *) change_scene_event, "menu");
    FACTORY(engine, new,
        factory_sprite("StartButton"),
        factory_position(300, 950, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((void *) save_editmap, entity->data)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(650, 950, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((void *) clear_editmap, NULL)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(1000, 950, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((void *) increase_size, NULL)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(1350, 950, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((void *) reduce_size, NULL)
    );
    FACTORY(engine, new, factory_sprite("StartButton"),
        factory_position(1700, 950, 1),
        factory_hover("StartButtonHover", "StartButton"),
        factory_click((void *) toggle_erase_mode, NULL)
    );
    map_entity(engine, textbox_entity(engine, new, VECF(245, 110), VECF(600, 40)), "map_name");
}
