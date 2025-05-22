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
#include "settings.h"
#include "vectors.h"
#include <SFML/Window/Joystick.h>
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
    engine_t *engine
)
{
    float speed = MOVE_SPEED * engine->delta_time;
    sfVector2f direction = {
        cos(player->renderer.camera.angle) * speed,
        sin(player->renderer.camera.angle) * speed
    };
    sfVector2f next = compute_pos(
        player->renderer.camera.pos,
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
    settings_t *set = get_mapped_entity(engine, "settings")->data;

    player->renderer.camera.angle +=
        (((float)set->rotation_speed * 0.01) * x) * engine->delta_time;
    if (player->renderer.camera.angle < 0)
        player->renderer.camera.angle += 2 * M_PI;
    if (player->renderer.camera.angle >= 2 * M_PI)
        player->renderer.camera.angle -= 2 * M_PI;
    sfRenderWindow_setMouseCursorVisible(engine->window, sfFalse);
    sfRenderWindow_setMouseCursorGrabbed(engine->window, sfFalse);
    sfMouse_setPositionRenderWindow(
        VECI(WINDOW_WIDTH_DIV_2, WINDOW_HEIGHT_DIV_2),
        engine->window
    );
}
