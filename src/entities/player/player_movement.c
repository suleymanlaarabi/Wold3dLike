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

static sfVector2f get_factors(sfVector2f axis, const float dead_zone,
    const float max_axis_value)
{
    return (sfVector2f){
        (fabs(axis.x) > dead_zone * max_axis_value) ?
            axis.x / max_axis_value : 0.f,
        (fabs(axis.y) > dead_zone * max_axis_value) ?
            axis.y / max_axis_value : 0.f
    };
}

static sfVector2f get_axis_values(void)
{
    return (sfVector2f){sfJoystick_getAxisPosition(0, sfJoystickX),
        sfJoystick_getAxisPosition(0, sfJoystickY)};
}

static sfVector2f compute_controller_pos(sfVector2f next,
    float speed, sfVector2f direction)
{
    const float dead_zone = 0.2f;
    const float max_axis_value = 100.f;
    sfVector2f perp_dir = {0};
    sfVector2f axis = {0};
    sfVector2f factors = {0};

    if (sfJoystick_isConnected(0)) {
        axis = get_axis_values();
        factors = get_factors(axis, dead_zone, max_axis_value);
        perp_dir = (sfVector2f){(-direction.y), direction.x};
        next.x += speed * (-factors.y) * direction.x;
        next.y += speed * (-factors.y) * direction.y;
        next.x += speed * factors.x * perp_dir.x;
        next.y += speed * factors.x * perp_dir.y;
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
    next = compute_controller_pos(next, speed, direction);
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
        cosf(player->renderer.camera.angle) * speed,
        sinf(player->renderer.camera.angle) * speed
    };
    sfVector2f next = compute_pos(
        VECF(player->renderer.camera.pos.x, player->renderer.camera.pos.y),
        direction,
        speed,
        player->renderer.camera.angle
    );

    if (!is_wall(map, next.x / TILE_SIZE, next.y / TILE_SIZE)) {
        player->renderer.camera.pos.x = next.x;
        player->renderer.camera.pos.y = next.y;
    }
}

void update_player_angle(
    engine_t *engine,
    player_t *player
)
{
    sfVector2i mouse_pos = sfMouse_getPositionRenderWindow(engine->window);
    float x = mouse_pos.x - WINDOW_WIDTH_DIV_2;
    float y = mouse_pos.y - WINDOW_HEIGHT_DIV_2;

    player->renderer.camera.angle += (ROTATION_SPEED * x) * engine->delta_time;
    if (player->renderer.camera.angle < 0)
        player->renderer.camera.angle += 2 * M_PI;
    if (player->renderer.camera.angle >= 2 * M_PI)
        player->renderer.camera.angle -= 2 * M_PI;
    player->renderer.camera.angle_y += (130 * y) * engine->delta_time;
    sfRenderWindow_setMouseCursorVisible(engine->window, sfFalse);
    sfRenderWindow_setMouseCursorGrabbed(engine->window, sfFalse);
    sfMouse_setPositionRenderWindow(
        VECI(WINDOW_WIDTH_DIV_2, WINDOW_HEIGHT_DIV_2),
        engine->window
    );
}
