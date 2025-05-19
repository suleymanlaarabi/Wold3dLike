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
