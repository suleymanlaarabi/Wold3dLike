/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "edit_map.h"
#include "engine.h"
#include "scene_utils.h"
#include "scene.h"

static const sfColor index_colors[3] = {
    RGB(0, 0, 0),
    RGB(255, 255, 255),
    RGB(255, 0, 0)
};

static sfVector2i get_mouse_cell(
    const engine_t *engine,
    const editmap_state_t *map_state
)
{
    float mx = engine->mouse_pos.x;
    float my = engine->mouse_pos.y;
    int cs = map_state->cell_size;

    return VECI(((mx - (250. - cs)) / cs), ((my - 195.) / cs));
}

static bool cell_in_bounds(const wolf_map_t *map, sfVector2i cell)
{
    return cell.x >= 0 && cell.x < map->len_x
        && cell.y >= 0 && cell.y < map->len_y;
}

static bool handle_cell_interaction(
    int **map_array,
    sfVector2i cell,
    bool erase
)
{
    if (sfMouse_isButtonPressed(sfMouseLeft)) {
        map_array[cell.y][cell.x] = erase ? 0 : 2;
        return true;
    }
    if (map_array[cell.y][cell.x] != 2) {
        map_array[cell.y][cell.x] = 1;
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

    for (int y = 0; y < cur_map->len_y; ++y) {
        for (int x = 0; x < cur_map->len_x; ++x) {
            sfRectangleShape_setFillColor(
                shape,
                index_colors[cur_map->map[y][x]]
            );
            sfRectangleShape_setPosition(shape,
                VECF(BASE_X + x * cs, BASE_Y + y * cs)
            );
            sfRenderWindow_drawRectangleShape(win, shape, NULL);
        }
    }
}

void draw_map_edit(engine_t *engine, entity_t *entity)
{
    wolf_map_t *cur_map = get_mapped_entity(engine, "map")->data;
    editmap_state_t *map_state = entity->data;
    int **map_array = cur_map->map;
    sfVector2i hover = get_mouse_cell(engine, map_state);
    bool in_bounds = cell_in_bounds(cur_map, hover);
    bool clicked = false;
    int original = 0;

    if (in_bounds) {
        original = map_array[hover.y][hover.x];
        clicked = handle_cell_interaction(map_array, hover, map_state->erase);
    }
    draw_cells(engine, cur_map, map_state);
    if (in_bounds && !clicked) {
        map_array[hover.y][hover.x] = original;
    }
}
