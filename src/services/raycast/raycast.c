/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "raycast.h"
#include "map.h"
#include <math.h>

static __inline__ dda_state_t dda_init(
    sfVector2f pos,
    sfVector2f dir
)
{
    dda_state_t s = {
        .delta = { fabsf(1.0f / dir.x), fabsf(1.0f / dir.y) },
        .map = { (pos.x / TILE_SIZE), (pos.y / TILE_SIZE) }
    };

    if (dir.x < 0) {
        s.step.x = -1;
        s.side.x = (pos.x - s.map.x * TILE_SIZE) / TILE_SIZE * s.delta.x;
    } else {
        s.step.x = 1;
        s.side.x = ((s.map.x + 1) * TILE_SIZE - pos.x) / TILE_SIZE * s.delta.x;
    }
    if (dir.y < 0) {
        s.step.y = -1;
        s.side.y = (pos.y - s.map.y * TILE_SIZE) / TILE_SIZE * s.delta.y;
    } else {
        s.step.y = 1;
        s.side.y = ((s.map.y + 1) * TILE_SIZE - pos.y) / TILE_SIZE * s.delta.y;
    }
    return s;
}

static __inline__ int dda_traverse(
    wolf_map_t *map,
    dda_state_t *s,
    map_el_t *el
)
{
    int hit_vertical;
    map_el_t **array = map->map;

    while (1) {
        hit_vertical = s->side.x < s->side.y;
        if (hit_vertical) {
            s->side.x += s->delta.x;
            s->map.x += s->step.x;
        } else {
            s->side.y += s->delta.y;
            s->map.y += s->step.y;
        }
        if (array[s->map.y][s->map.x].type != NONE) {
            *el = array[s->map.y][s->map.x];
            return !hit_vertical;
        }
    }
}

static __inline__ float dda_distance(
    dda_state_t *s,
    sfVector2f start,
    sfVector2f dir,
    int side
)
{
    float dist;

    if (side == 0) {
        dist =
            (s->map.x - start.x / TILE_SIZE + (1 - s->step.x) * 0.5f) / dir.x;
        s->perp_wall_dist = (s->side.x - s->delta.x);
    } else {
        dist =
            (s->map.y - start.y / TILE_SIZE + (1 - s->step.y) * 0.5f) / dir.y;
        s->perp_wall_dist = (s->side.y - s->delta.y);
    }
    return fabsf(dist) * TILE_SIZE;
}

void cast_ray(wolf_map_t *map, raycast_t ray, raycast_result_t *res)
{
    dda_state_t s = dda_init(ray.start, ray.direction);
    map_el_t el = {0};
    int side = dda_traverse(map, &s, &el);
    float dist = dda_distance(&s, ray.start, ray.direction, side);
    float wallx;
    float hit_x;

    if (side == 0)
        hit_x = ray.start.y / TILE_SIZE + s.perp_wall_dist * ray.direction.y;
    else
        hit_x = ray.start.x / TILE_SIZE + s.perp_wall_dist * ray.direction.x;
    hit_x -= floorf(hit_x);
    wallx = hit_x * TILE_SIZE;
    *res = (raycast_result_t) {
        .is_side_left = side,
        .dist = dist,
        .wallx = wallx,
        .map_value = el
    };
}
