/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "scene.h"

void left_map(
    engine_t *engine
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->pos.x -= state->cell_size;
}

void right_map(
    engine_t *engine
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->pos.x += state->cell_size;
}

void top_map(
    engine_t *engine
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->pos.y -= state->cell_size;
}

void bottom_map(
    engine_t *engine
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->pos.y += state->cell_size;
}
