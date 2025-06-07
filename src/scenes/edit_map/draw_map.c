/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "edit_map.h"
#include "engine.h"
#include "map.h"
#include "scene_utils.h"
#include "scene.h"
#include "enemy.h"
#include "player.h"
#include <SFML/System.h>
#include <math.h>
#include <stdio.h>
#include <sys/types.h>

static const sfColor index_colors[5] = {
    RGB(0, 0, 0),
    RGB(255, 0, 0),
    RGB(255, 255, 255),
    RGB(0, 0, 255),
    RGB(0, 0, 0)
};

static sfVector2i get_mouse_cell(
    const engine_t *engine,
    const editmap_state_t *map_state
)
{
    float mx = engine->mouse_pos.x;
    float my = engine->mouse_pos.y;
    int cs = map_state->cell_size;

    return VECI(
        ((mx - map_state->pos.x - 5.) / cs),
        ((my - map_state->pos.y) / cs)
    );
}

static bool cell_in_bounds(const wolf_map_t *map, sfVector2i cell)
{
    return cell.x >= 0 && cell.x < map->len_x
        && cell.y >= 0 && cell.y < map->len_y;
}

static bool handle_cell_interaction(
    engine_t *engine,
    map_el_t **map_array,
    sfVector2i cell,
    bool erase,
    int val
)
{
    if (sfMouse_isButtonPressed(sfMouseLeft)) {
        if (map_array[cell.y][cell.x].type == PLAYER_TILE) {
            player_t *player = fetch_player(engine);
            player->renderer.camera.pos = (VECF(cell.x * TILE_SIZE, cell.y * TILE_SIZE));
            map_array[cell.y][cell.x].type = NONE;
            return true;
        }
        map_array[cell.y][cell.x].type = erase ? NONE : val;
        return true;
    }
    if (map_array[cell.y][cell.x].type != MAP_EL_LEN) {
        map_array[cell.y][cell.x].type = val;
    }
    return false;
}

static void draw_cells(
    engine_t *engine,
    const wolf_map_t *cur_map,
    const editmap_state_t *map_state
)
{
    int cs = map_state->cell_size;
    sfRectangleShape *shape = map_state->shape;
    sfRenderWindow *win = engine->window;
    sfVector2f base = VECF(map_state->pos.x, map_state->pos.y);
    int start_x = fmaxf(0, (0 - base.x) / cs);
    sfVector2f end = VECF(
        fminf(cur_map->len_x, (1920 - base.x) / cs + 1),
        fminf(cur_map->len_y, (1080 - base.y) / cs + 1)
    );

    for (int y = fmaxf(0, (0 - base.y) / cs); y < end.y; ++y) {
        for (int x = start_x; x < end.x; ++x) {
            sfRectangleShape_setFillColor(shape,
                index_colors[cur_map->map[y][x].type]);
            sfRectangleShape_setPosition(shape,
                VECF(base.x + x * cs, base.y + y * cs));
            sfRenderWindow_drawRectangleShape(win, shape, NULL);
        }
    }
}

void draw_map_edit(engine_t *engine, entity_t *entity)
{
    ulong selected_map = (ulong) get_mapped_entity(engine,
        "selector")->data + 1;
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;
    editmap_state_t *map_state = entity->data;
    map_el_t **map_array = cur_map->map;
    sfVector2i hover = get_mouse_cell(engine, map_state);
    bool in_bounds = cell_in_bounds(cur_map, hover);
    bool clicked = false;
    int original = 0;

    if (in_bounds) {
        original = map_array[hover.y][hover.x].type;
        clicked = handle_cell_interaction(
            engine, map_array, hover, map_state->erase, (int) selected_map);
    }
    draw_cells(engine, cur_map, map_state);
    if (in_bounds && !clicked) {
        map_array[hover.y][hover.x].type = original;
    }
}
