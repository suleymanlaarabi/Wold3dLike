/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include "map.h"
#include <math.h>

void update_player_position(
    wolf_map_t *map,
    player_t *player,
    float delta_time
)
{
    float next_x = player->pos.x;
    float next_y = player->pos.y;

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        next_x += cosf(player->angle) * MOVE_SPEED * delta_time;
        next_y += sinf(player->angle) * MOVE_SPEED * delta_time;
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        next_x -= cosf(player->angle) * MOVE_SPEED * delta_time;
        next_y -= sinf(player->angle) * MOVE_SPEED * delta_time;
    }
    if (!is_wall(map, next_x / TILE_SIZE, next_y / TILE_SIZE)) {
        player->pos.x = next_x;
        player->pos.y = next_y;
    }
}

void update_player_angle(player_t *player, float delta_time)
{
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        player->angle -= ROTATION_SPEED * delta_time;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        player->angle += ROTATION_SPEED * delta_time;
    if (player->angle < 0)
        player->angle += 2 * M_PI;
    if (player->angle >= 2 * M_PI)
        player->angle -= 2 * M_PI;
}
