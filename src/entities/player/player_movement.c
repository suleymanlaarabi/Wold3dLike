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
#include <SFML/Window/Event.h>
#include <SFML/Window/Joystick.h>
#include <math.h>

static sfVector2f compute_controller_pos(
    sfVector2f next,
    float *speed
)
{
    float x_axis = .0;
    float y_axis = .0;
    float x_factor = .0;
    float y_factor = .0;
    float dead_zone = .0;

    if (sfJoystick_isConnected(0)) {
        x_axis = sfJoystick_getAxisPosition(0, sfJoystickX);
        y_axis = sfJoystick_getAxisPosition(0, sfJoystickY);
        x_factor = x_axis / 100.f;
        y_factor = y_axis / 100.f;
        dead_zone = 0.2f;
        if (fabs(x_factor) < dead_zone)
            x_factor = 0.f;
        if (fabs(y_factor) < dead_zone)
            y_factor = 0.f;
        next.x += *speed * x_factor;
        next.y += *speed * y_factor;
    }
    return next;
}

static sfVector2f compute_pos(
    sfVector2f next,
    sfVector2f direction,
    float speed,
    float angle
)
{
    next = compute_controller_pos(next, &speed);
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
