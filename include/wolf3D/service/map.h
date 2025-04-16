/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __GAME_MAP_H_
    #define __GAME_MAP_H_
    #include <sys/types.h>
    #include <stdbool.h>
    #define TILE_SIZE 64

typedef struct {
    int len_x;
    int len_y;
    int **map;
} wolf_map_t;

bool load_map_from_file(wolf_map_t *map, const char *path);
bool save_map_file(wolf_map_t *map, const char *path);
void free_wolf_map(wolf_map_t *map);

bool is_wall(wolf_map_t *map, int x, int y);

#endif
