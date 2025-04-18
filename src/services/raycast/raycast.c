/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "raycast.h"
#include <math.h>

raycast_result_t cast_ray(wolf_map_t *map, raycast_t ray)
{
    int map_x = (ray.start.x / TILE_SIZE);
    int map_y = (ray.start.y / TILE_SIZE);

    float delta_dist_x = fabsf(1.0f / ray.direction.x);
    float delta_dist_y = fabsf(1.0f / ray.direction.y);

    float side_dist_x = 0;
    float side_dist_y = 0;

    int step_x = 0;
    int step_y = 0;
    int hit = 0;
    int side = 0;

    float distance = 0;

    if (ray.direction.x < 0) {
        step_x = -1;
        side_dist_x = (ray.start.x - map_x * TILE_SIZE) / TILE_SIZE * delta_dist_x;
    } else {
        step_x = 1;
        side_dist_x = ((map_x + 1) * TILE_SIZE - ray.start.x) / TILE_SIZE * delta_dist_x;
    }

    if (ray.direction.y < 0) {
        step_y = -1;
        side_dist_y = (ray.start.y - map_y * TILE_SIZE) / TILE_SIZE * delta_dist_y;
    } else {
        step_y = 1;
        side_dist_y = ((map_y + 1) * TILE_SIZE - ray.start.y) / TILE_SIZE * delta_dist_y;
    }

    while (!hit) {
        if (side_dist_x < side_dist_y) {
            side_dist_x += delta_dist_x;
            map_x += step_x;
            side = 0;
        } else {
            side_dist_y += delta_dist_y;
            map_y += step_y;
            side = 1;
        }

        if (is_wall(map, map_x, map_y)) {
            hit = 1;
        }
    }
    if (side == 0) {
        distance = (map_x - ray.start.x / TILE_SIZE + (1 - step_x) / 2.0f) / ray.direction.x;
    } else {
        distance = (map_y - ray.start.y / TILE_SIZE + (1 - step_y) / 2.0f) / ray.direction.y;
    }


    return (raycast_result_t) {
        .distance = fabsf(distance) * TILE_SIZE,
        .is_side_left = side
    };
}
