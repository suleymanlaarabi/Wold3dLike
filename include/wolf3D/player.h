/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_PLAYER_H_
    #define __WOLF_PLAYER_H_
    #include "engine.h"
    #include "service/map.h"
    #include "vec.h"
    #include <SFML/System.h>
    #include <sys/types.h>
    #include <stdbool.h>

typedef struct {
    float angle;
    float fov;
    float render_distance;
    sfVector2f screen_size;
} camera_t;

typedef struct {
    sfVector2f pos;
    sfVector2f direction;
    float speed;
    camera_t camera;
} player_t;

void apply_camera_raycast(
    const wolf_map_t *map,
    const player_t *player,
    my_vec_t *raycast_result
);

void create_player_entity(
    entity_t *entity,
    player_t *player
);


// VIEW
entity_t *new_player_view(
    engine_t *engine,
    scene_t *scene
);

#endif
