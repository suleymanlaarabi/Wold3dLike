/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "entity_kit.h"
#include "map.h"
#include <SFML/Window/Event.h>
#include <math.h>

void update_player_position(wolf_map_t *map, player_t *player)
{
    float next_x = player->x;
    float next_y = player->y;
    int map_x = 0;
    int map_y = 0;

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        next_x += cosf(player->angle) * MOVE_SPEED;
        next_y += sinf(player->angle) * MOVE_SPEED;
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        next_x -= cosf(player->angle) * MOVE_SPEED;
        next_y -= sinf(player->angle) * MOVE_SPEED;
    }
    map_x = (int)(next_x / TILE_SIZE);
    map_y = (int)(next_y / TILE_SIZE);
    if (!is_wall(map, map_x, map_y)) {
        player->x = next_x;
        player->y = next_y;
    }
}

void update_player_angle(player_t *player)
{
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        player->angle -= ROTATION_SPEED;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        player->angle += ROTATION_SPEED;
    if (player->angle < 0)
        player->angle += 2 * M_PI;
    if (player->angle >= 2 * M_PI)
        player->angle -= 2 * M_PI;
}
