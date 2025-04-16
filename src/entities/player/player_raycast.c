/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include <SFML/Graphics.h>
#include <math.h>

float cast_single_ray(
    wolf_map_t *map,
    player_t *player,
    float ray_angle
)
{
    float ray_x = player->x;
    float ray_y = player->y;
    float step = 1.0f;
    int map_x = 0;
    int map_y = 0;
    float dx = 0.0;
    float dy = 0.0;

    do {
        ray_x += cosf(ray_angle) * step;
        ray_y += sinf(ray_angle) * step;
        map_x = ray_x / TILE_SIZE;
        map_y = ray_y / TILE_SIZE;
    } while (!is_wall(map, map_x, map_y));
    dx = ray_x - player->x;
    dy = ray_y - player->y;
    return sqrtf(dx * dx + dy * dy);
}

void cast_all_rays(
    wolf_map_t *map,
    sfRenderWindow *window,
    player_t *player
)
{
    float ray_angle = player->angle - (FOV / 2);
    float angle_step = FOV / NUM_RAYS;
    float dist = 0.0;
    float corrected = 0.0;
    float wall_height = 0.0;

    for (int i = 0; i < NUM_RAYS; i++) {
        dist = cast_single_ray(map, player, ray_angle);
        corrected = dist * cos(ray_angle - player->angle);
        wall_height = (TILE_SIZE / corrected) * (WINDOW_WIDTH / 2);
        render_wall_column(window, i, wall_height, sfColor_fromRGB(200, 0, 0));
        ray_angle += angle_step;
    }
}
