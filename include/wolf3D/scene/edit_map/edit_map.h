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
    #include <SFML/Graphics.h>
    #include <linux/limits.h>
    #include <stdbool.h>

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

#endif
