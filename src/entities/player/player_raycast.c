/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include "engine.h"
#include "map.h"
#include "player.h"
#include "raycast.h"
#include "enemy.h"
#include <SFML/System/Vector2.h>
#include <math.h>

void cast_player_rays(engine_t *engine, wolf_map_t *map, player_t *player)
{
    static raycast_result_t rays[(uint)WINDOW_WIDTH] = {0};
    float sa = player->dir.y;
    float ca = player->dir.x;
    float angle = player->renderer.camera.angle;
    float ray_angle = angle - FOV_DIV_2;
    raycast_t r = { .start = player->renderer.camera.pos };
    float correction;
    my_vec_t *enemies = fetch_enemies(engine);

    for (int i = 0; i < NUM_RAYS; i++) {
        r.direction.x = cosf(ray_angle);
        r.direction.y = sinf(ray_angle);
        cast_ray(map, r, rays + i);
        correction = rays[i].dist * (r.direction.x * ca + r.direction.y * sa);
        render_wall_column(player, rays[i], TS / correction * WWD2, i);
        ray_angle += ANGLE_STEP;
    }
    draw_objs(engine, player, &player->objs, rays);
    draw_objs(engine, player, &player->players, rays);
    draw_objs(engine, player, enemies, rays);
}
