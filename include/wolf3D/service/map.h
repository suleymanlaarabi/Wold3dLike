/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __GAME_MAP_H_
    #define __GAME_MAP_H_
    #include "engine.h"
    #include <sys/types.h>
    #include <stdbool.h>
    #define TILE_SIZE 64
    #define TS 64
    #define INV_TILE_SIZE 0.015625
    #define ITS 0.015625

    #define MINIMAP_SIZE 256
    #define MINIMAP_POS_X 1665
    #define MINIMAP_POS_Y 0
    #define WORLD_CELL_SIZE 64.0f

typedef enum {
    NONE,
    BRICK_WALL,
    DOOR,
    PLAYER_TILE,
    MAP_EL_LEN
} map_el_type_t;

typedef struct {
    map_el_type_t type;
} map_el_t;

typedef struct {
    char *name;
    int len_x;
    int len_y;
    map_el_t **map;
} wolf_map_t;

typedef void (*interaction_func_t)(engine_t *, sfVector2i pos);

wolf_map_t *read_map(const char *filename);
bool save_map(const char *path, wolf_map_t *map);
void free_wolf_map(wolf_map_t *map);
void fill_map_border(wolf_map_t *map);
wolf_map_t *default_map(void);
bool is_wall(wolf_map_t *map, int x, int y);
void clear_wolf_map(wolf_map_t *map);
wolf_map_t *alloc_map(uint size, const char *name);
wolf_map_t *generate_map_random(uint size);
void place_house(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size
);
int can_place_house(
    wolf_map_t *map,
    sfVector2i pos,
    sfVector2i size
);
void generate_houses(wolf_map_t *map);
void create_paths(wolf_map_t *map);
void add_wall_extensions(wolf_map_t *map, uint size, uint i, uint j);
void generate_walls_and_doors(wolf_map_t *map, uint size);
void place_door(wolf_map_t *map, uint size);
void place_door_rand(wolf_map_t *map, uint size);

#endif
