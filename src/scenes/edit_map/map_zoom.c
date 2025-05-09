/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "my.h"
#include "scene.h"

void reset_tile_rect_shape(editmap_state_t *state)
{
    sfRectangleShape_setSize(state->shape, VECF_SPLAT(state->cell_size));
    sfRectangleShape_setFillColor(state->shape, sfBlack);
    sfRectangleShape_setOutlineThickness(state->shape, 3);
    sfRectangleShape_setOutlineColor(state->shape, sfWhite);
}

void reduce_cell_size(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->cell_size -= 3;
    reset_tile_rect_shape(state);
}

void increase_cell_size(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->cell_size += 3;
    reset_tile_rect_shape(state);
}

void update_size(
    engine_t *engine,
    sfEvent *evt
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    if (evt->mouseWheel.delta < 0)
        state->cell_size -= 3;
    if (evt->mouseWheel.delta > 0)
        state->cell_size += 3;
    if (state->cell_size < 15) {
        state->cell_size = 15;
    }
    reset_tile_rect_shape(state);
}
