/*
** EPITECH PROJECT, 2025
** The-Wolf3D
** File description:
** editmap_utils
*/

#include "engine.h"
#include "entity_kit.h"
#include "map.h"
#include "my.h"
#include "scene.h"
#include <SFML/Graphics.h>
#include <linux/limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "edit_map.h"

void clear_editmap(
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

void save_editmap(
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

void toggle_erase_mode(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->erase = !state->erase;
}

void increase_size(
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

void reduce_size(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    map->len_y -= 1;
    map->len_x -= 1;
}
