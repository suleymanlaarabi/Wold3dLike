/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include "obj.h"
#include "player.h"
#include "raycast.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static void draw_obj(
    engine_t *engine,
    wolf_obj_t *obj,
    float scale,
    sfVector2f pos
)
{
    if (scale > 3.f)
        scale = 3.f;
    sfSprite_setScale(obj->spr, VECF_SPLAT(scale * obj->scale));
    sfSprite_setPosition(obj->spr, VECF(pos.x, pos.y + (obj->y * scale)));
    sfRenderWindow_drawSprite(engine->window, obj->spr, NULL);
}

static sfVector2f cpt_trans(
    sfVector2f pos,
    float inv_det,
    sfVector2f dir,
    sfVector2f plane
)
{
    return VECF(
        inv_det * (dir.y * pos.x - dir.x * pos.y),
        inv_det * (-plane.y * pos.x + plane.x * pos.y)
    );
}

static float compute_distance(
    sfVector2f pos,
    sfVector2f cam_pos
)
{
    sfVector2f odir = VECF(
        pos.x - cam_pos.x,
        pos.y - cam_pos.y
    );

    return sqrt(odir.x * odir.x + odir.y * odir.y);
}

static int cmp_obj_dist(wolf_obj_t *a, wolf_obj_t *b)
{
    if (a->dist < b->dist)
        return 1;
    if (a->dist > b->dist)
        return -1;
    return 0;
}

static void compute_and_sort(
    player_t *player,
    my_vec_t *vec,
    engine_t *engine
)
{
    wolf_obj_t *objs = vec->data;
    uint len = vec->length;
    sfVector2f dir = player->dir;
    sfVector2f plane = VECF(-dir.y * 0.5555f, dir.x * 0.5555f);
    float inv_det = 1.0f / (plane.x * dir.y - dir.x * plane.y);
    sfVector2f cpos = player->renderer.camera.pos;

    for (uint i = 0; i < len; i++) {
        objs[i].ts = cpt_trans(
            VECF(objs[i].pos.x - cpos.x, objs[i].pos.y - cpos.y),
            inv_det, dir, plane
        );
        objs[i].dist = compute_distance(objs[i].pos, cpos);
        if (objs[i].dist <= 100.f && objs[i].interaction_func) {
            objs[i].interaction_func(engine, &objs[i]);
        }
    }
    qsort(objs, len, sizeof(wolf_obj_t), (void *) cmp_obj_dist);
}

void draw_objs(
    engine_t *engine,
    player_t *player,
    my_vec_t *vec,
    raycast_result_t *rays
)
{
    wolf_obj_t *objs = vec->data;
    uint len = vec->length;
    int xi;

    compute_and_sort(player, vec, engine);
    for (uint i = 0; i < len; i++) {
        objs[i].enabled = false;
        if (objs[i].ts.y <= 0)
            continue;
        xi = (WINDOW_WIDTH_DIV_2 * (1 + objs[i].ts.x / objs[i].ts.y));
        if (xi < 0 || xi >= WINDOW_WIDTH || rays[xi].dist <= objs[i].dist)
            continue;
        objs[i].enabled = true;
        draw_obj(engine, &objs[i],
            WINDOWD2TAN / objs[i].dist / TILE_SIZE,
            VECF((float)xi, WINDOW_HEIGHT_DIV_2)
        );
    }
}
