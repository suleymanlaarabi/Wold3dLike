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
#include <SFML/Window/Event.h>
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
            cur_map->map[y][x].type = 0;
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
    my_vec_t *maps = get_mapped_entity(engine, "list_maps")->data;
    char path[PATH_MAX];

    free_all_maps(maps->data, maps->length);
    maps->length = 0;
    sprintf(path, "./assets/maps/%s.wtf", tb->input);
    save_map(path, cur_map);
    list_maps(maps, "./assets/maps");
}

void toggle_erase_mode(
    engine_t *engine,
    NOUSED entity_t *entity
)
{
    editmap_state_t *state = get_mapped_entity(engine, "editmap")->data;

    state->erase = !state->erase;
}

void increase_size(engine_t *engine, NOUSED entity_t *entity)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;
    int new_len_x = map->len_x + MAP_SIZE_INCREMENT;
    int new_len_y = map->len_y + MAP_SIZE_INCREMENT;

    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = realloc(map->map[i], sizeof(map_el_t) * new_len_x);
        for (int j = map->len_x; j < new_len_x; j++)
            map->map[i][j].type = 0;
    }
    map->map = realloc(map->map, sizeof(map_el_t *) * new_len_y);
    for (int i = map->len_y; i < new_len_y; i++)
        map->map[i] = calloc(new_len_x, sizeof(map_el_t));
    map->len_x = new_len_x;
    map->len_y = new_len_y;
}

void reduce_size(engine_t *engine, NOUSED entity_t *entity)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    if (map->len_x <= MAP_SIZE_INCREMENT || map->len_y <= MAP_SIZE_INCREMENT)
        return;
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = realloc(map->map[i],
            sizeof(map_el_t) * (map->len_x - MAP_SIZE_INCREMENT));
    }
    free(map->map[map->len_y - MAP_SIZE_INCREMENT]);
    map->map = realloc(map->map,
        sizeof(map_el_t *) * (map->len_y - MAP_SIZE_INCREMENT));
    map->len_x -= MAP_SIZE_INCREMENT;
    map->len_y -= MAP_SIZE_INCREMENT;
}
