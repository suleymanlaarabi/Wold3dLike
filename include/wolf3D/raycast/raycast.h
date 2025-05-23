/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_RAYCAST_H_
    #define __WOLF_RAYCAST_H_
    #include "engine.h"
    #include "map.h"
    #include <SFML/Graphics.h>
    #include <SFML/System.h>
    #include <math.h>
    #include <sys/types.h>
    #include <stdbool.h>
    #define DDA_DIR(v) fabsf(v != 0.0f ? 1.0f / v : 1e30f)
    #define DDA(d, m) ((dda_state_t) { .delta = d, .map = m })
    #define DDA_MAP(p) VECI(p.x * ITS, p.y * ITS)
    #define INIT_DDA(d, p) DDA(VECF(DDA_DIR(d.x), DDA_DIR(d.y)), DDA_MAP(p))

// DDA
typedef struct {
    sfVector2i map;
    sfVector2f delta;
    sfVector2f side;
    sfVector2i step;
    float perp_wall_dist;
} dda_state_t;

typedef struct {
    sfVector2f start;
    sfVector2f direction;
} raycast_t;

typedef struct {
    bool is_side_left;
    float dist;
    int wallx;
    map_el_t map_value;
    sfVector2i pos;
} raycast_result_t;

float cast_single_ray(wolf_map_t *map, raycast_t ray);


static inline dda_state_t dda_init(sfVector2f pos, sfVector2f dir)
{
    dda_state_t s = INIT_DDA(dir, pos);

    if (dir.x < 0) {
        s.step.x = -1;
        s.side.x = (pos.x - s.map.x * TS) * ITS * s.delta.x;
    } else {
        s.step.x = 1;
        s.side.x = ((s.map.x + 1) * TS - pos.x) * ITS * s.delta.x;
    }
    if (dir.y < 0) {
        s.step.y = -1;
        s.side.y = (pos.y - s.map.y * TS) * ITS * s.delta.y;
    } else {
        s.step.y = 1;
        s.side.y = ((s.map.y + 1) * TS - pos.y) * ITS * s.delta.y;
    }
    return s;
}

static inline float dda_dist(
    dda_state_t *s,
    raycast_t r,
    bool side
)
{
    float dist;

    if (side == 0) {
        dist = (s->map.x - (r.start.x * ITS) +
            (1 - s->step.x) * 0.5f) / r.direction.x;
        s->perp_wall_dist = s->side.x - s->delta.x;
    } else {
        dist = (s->map.y - (r.start.y * ITS) +
            (1 - s->step.y) * 0.5f) / r.direction.y;
        s->perp_wall_dist = s->side.y - s->delta.y;
    }
    return fabsf(dist) * TS;
}

static inline int dda_traverse(wolf_map_t *map, dda_state_t *s, map_el_t *el)
{
    int hit_vertical;
    map_el_t **array = map->map;
    map_el_t val;

    while (1) {
        hit_vertical = (s->side.x < s->side.y);
        if (hit_vertical) {
            s->side.x += s->delta.x;
            s->map.x += s->step.x;
        } else {
            s->side.y += s->delta.y;
            s->map.y += s->step.y;
        }
        val = array[s->map.y][s->map.x];
        if (val.type != NONE) {
            *el = val;
            return !hit_vertical;
        }
    }
}

static inline void cast_ray(
    wolf_map_t *map,
    raycast_t ray,
    raycast_result_t *res
)
{
    dda_state_t s = dda_init(ray.start, ray.direction);
    map_el_t el;
    int side = dda_traverse(map, &s, &el);
    float dist = dda_dist(&s, ray, side);
    float hit_x = (side == 0)
        ? ray.start.y * ITS + s.perp_wall_dist * ray.direction.y
        : ray.start.x * ITS + s.perp_wall_dist * ray.direction.x;

    hit_x -= floorf(hit_x);
    *res = (raycast_result_t) {
        .is_side_left = side,
        .dist = dist,
        .wallx = hit_x * TS,
        .map_value = el,
        .pos = s.map
    };
}

#endif
