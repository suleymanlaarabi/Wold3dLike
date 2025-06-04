/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** edit_map
*/

#ifndef INCLUDED_EDIT_MAP_H
    #define INCLUDED_EDIT_MAP_H
    #include "engine.h"
    #include "my.h"
    #include "scene.h"
    #include <SFML/Graphics.h>
    #include <linux/limits.h>
    #include <stdbool.h>
    #define MAP_SIZE_INCREMENT 1

void clear_editmap(
    NOUSED engine_t *engine,
    NOUSED entity_t *entity
);

void save_editmap(
    engine_t *engine,
    NOUSED entity_t *entity
);

void toggle_erase_mode(
    engine_t *engine,
    NOUSED entity_t *entity
);

void increase_size(
    engine_t *engine,
    NOUSED entity_t *entity
);

void reduce_size(
    engine_t *engine,
    NOUSED entity_t *entity
);

void reduce_cell_size(
    engine_t *engine,
    NOUSED entity_t *entity
);

void increase_cell_size(
    engine_t *engine,
    NOUSED entity_t *entity
);

void bottom_map(
    engine_t *engine
);

void top_map(
    engine_t *engine
);

void left_map(
    engine_t *engine
);

void right_map(
    engine_t *engine
);

void update_size(
    engine_t *engine,
    sfEvent *evt
);

void reset_tile_rect_shape(editmap_state_t *state);

void draw_map_edit(engine_t *engine, entity_t *entity);

void spawn_ui(engine_t *engine, scene_t *new);

entity_t *add_map_selector(
    scene_t *scene,
    engine_t *engine
);

void free_all_maps(map_file_t *array, uint len);
void free_list_maps(my_vec_t *maps);

#endif
