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
    wolf_map_t *map,
    player_t *player
)
{
    float angle = player->renderer.camera.angle;
    float ray_angle = angle - FOV_DIV_2;
    raycast_result_t result;
    float corrected = 0.0;
    raycast_t ray = { .start = player->renderer.camera.pos };

    for (int i = 0; i < NUM_RAYS; i++) {
        ray.direction = VECF(cosf(ray_angle), sinf(ray_angle));
        result = cast_ray(map, ray);
        corrected = result.distance * cos(ray_angle - angle);
        render_wall_column(
            &player->renderer.wall_renderer,
            result,
            (TILE_SIZE / corrected) * WINDOW_WIDTH_DIV_2,
            i
        );
        ray_angle += ANGLE_STEP;
    }
}
