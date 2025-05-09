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

void increase_size(engine_t *engine, NOUSED entity_t *entity)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = realloc(map->map[i], sizeof(int) * (map->len_x + 1));
        map->map[i][map->len_x].type = 0;
    }
    map->map = realloc(map->map, sizeof(int *) * (map->len_y + 1));
    map->map[map->len_y] = calloc(map->len_x + 1, sizeof(int));
    map->len_x += 1;
    map->len_y += 1;
}

void reduce_size(engine_t *engine, NOUSED entity_t *entity)
{
    wolf_map_t *map = get_mapped_entity(engine, "map")->data;

    if (map->len_x <= 1 || map->len_y <= 1)
        return;
    for (int i = 0; i < map->len_y; i++) {
        map->map[i] = realloc(map->map[i], sizeof(int) * (map->len_x - 1));
    }
    free(map->map[map->len_y - 1]);
    map->map = realloc(map->map, sizeof(int *) * (map->len_y - 1));
    map->len_x -= 1;
    map->len_y -= 1;
}
