/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "entity_kit.h"
#include "map.h"
#include "player.h"
#include "my_math.h"
#include "vectors.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Vector2.h>
#include <math.h>

static sfVector2f compute_pos(
    sfVector2f next,
    sfVector2f direction,
    float speed,
    float angle
)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        next.x += direction.x;
        next.y += direction.y;
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        next.x -= direction.x;
        next.y -= direction.y;
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        direction = direction_from_rad_angle(RAD(angle + 90));
        next.x -= direction.x * speed;
        next.y -= direction.y * speed;
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        direction = direction_from_rad_angle(RAD(angle - 90));
        next.x -= direction.x * speed;
        next.y -= direction.y * speed;
    }
    return next;
}

void update_player_position(
    wolf_map_t *map,
    player_t *player,
    float delta_time
)
{
    float speed = MOVE_SPEED * delta_time;
    sfVector2f direction = {
        cosf(player->angle) * speed,
        sinf(player->angle) * speed
    };
    sfVector2f next = compute_pos(
        VECF(player->pos.x, player->pos.y),
        direction,
        speed,
        player->angle
    );

    if (!is_wall(map, next.x / TILE_SIZE, next.y / TILE_SIZE)) {
        player->pos.x = next.x;
        player->pos.y = next.y;
    }
}

void update_player_angle(
    engine_t *engine,
    player_t *player
)
{
    float x = sfMouse_getPositionRenderWindow(
        engine->window
    ).x - WINDOW_WIDTH_DIV_2;

    player->angle += (ROTATION_SPEED * x) * engine->delta_time;
    if (player->angle < 0)
        player->angle += 2 * M_PI;
    if (player->angle >= 2 * M_PI)
        player->angle -= 2 * M_PI;
    sfRenderWindow_setMouseCursorVisible(engine->window, sfFalse);
    sfRenderWindow_setMouseCursorGrabbed(engine->window, sfFalse);
    sfMouse_setPositionRenderWindow(
        VECI(WINDOW_WIDTH_DIV_2, WINDOW_HEIGHT_DIV_2),
        engine->window
    );
}
