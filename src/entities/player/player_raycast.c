/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include "player.h"
#include "raycast.h"
#include <SFML/Graphics.h>
#include <math.h>

void cast_player_rays(
    wolf_map_t *map,
    player_t *player
)
{
    float ray_angle = player->angle - FOV_DIV_2;
    raycast_result_t result;
    float corrected = 0.0;
    float wall_height = 0.0;
    raycast_t ray = {
        .start = {.x = player->x, .y = player->y },
    };

    for (int i = 0; i < NUM_RAYS; i++) {
        ray.direction.x = cosf(ray_angle);
        ray.direction.y = sinf(ray_angle);
        result = cast_ray(map, ray);
        corrected = result.distance * cos(ray_angle - player->angle);
        wall_height = (TILE_SIZE / corrected) * WINDOW_WIDTH_DIV_2;
        render_wall_column(
            &player->renderer,
            wall_height,
            i,
            result.is_side_left ? sfRed: sfColor_fromRGB(200, 0, 0)
        );
        ray_angle += ANGLE_STEP;
    }
}
