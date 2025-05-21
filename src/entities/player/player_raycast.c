/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include <math.h>
#include <math.h>
#include "engine.h"
#include "map.h"
#include "player.h"
#include "raycast.h"

void cast_player_rays(
    engine_t *engine,
    wolf_map_t *map,
    player_t *player
)
{
    static raycast_result_t rays[(uint)WINDOW_WIDTH] = {0};
    float angle = player->renderer.camera.angle;
    float ray_angle = angle - FOV_DIV_2;
    raycast_result_t result;
    raycast_t ray = { .start = player->renderer.camera.pos };

    for (int i = 0; i < NUM_RAYS; i++) {
        ray.direction = VECF(cosf(ray_angle), sinf(ray_angle));
        cast_ray(map, ray, &result);
        render_wall_column(player, result,
            (TILE_SIZE / (result.dist * cos(ray_angle - angle)))
            * WINDOW_WIDTH_DIV_2, i);
        ray_angle += ANGLE_STEP;
        rays[i] = result;
    }
    draw_objs(engine, player, &player->objs, rays);
    draw_objs(engine, player, &player->players, rays);
}
