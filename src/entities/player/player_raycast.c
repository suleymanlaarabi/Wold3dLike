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
    float ray_angle = player->angle - FOV_DIV_2;
    raycast_result_t result;
    float corrected = 0.0;
    raycast_t ray = { .start = player->pos };

    for (int i = 0; i < NUM_RAYS; i++) {
        ray.direction = VECF(cosf(ray_angle), sinf(ray_angle));
        result = cast_ray(map, ray);
        corrected = result.distance * cos(ray_angle - player->angle);
        render_wall_column(
            &player->renderer,
            (TILE_SIZE / corrected) * WINDOW_WIDTH_DIV_2,
            i,
            result.is_side_left ? sfRed : sfColor_fromRGB(200, 0, 0)
        );
        ray_angle += ANGLE_STEP;
    }
}
