/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#ifndef __GAME_SCENE_H__
    #define __GAME_SCENE_H__
    #include "engine.h"
    #include "map.h"
    #include "vec.h"
    #include <SFML/System.h>

typedef struct {
    char *name;
    wolf_map_t *map;
} map_file_t;

typedef struct {
    sfVector2f pos;
    float cell_size;
    sfRectangleShape *shape;
    bool erase;
} editmap_state_t;

void menu(engine_t *engine, scene_t *new);
void game(engine_t *engine, scene_t *new);
void maps(engine_t *engine, scene_t *new);
void inventory(engine_t *engine, scene_t *new);

void list_maps(my_vec_t *maps, const char *path);
void editmap(engine_t *engine, scene_t *new);
void game_over(engine_t *engine, scene_t *new);
void win_screen(engine_t *engine, scene_t *new);

#endif
