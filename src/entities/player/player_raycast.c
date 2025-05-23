/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Graphics.h>
#include "engine.h"
#include "map.h"
#include "player.h"
#include "raycast.h"
#include "enemy.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Vector2.h>
#include <SFML/Window/Keyboard.h>
#include <math.h>
#include "interactions.h"
#include <stdio.h>

static void handle_interaction(
    raycast_result_t *rays,
    sfSprite *spr,
    engine_t *engine,
    wolf_map_t *map
)
{
    raycast_result_t result = rays[WWD2U];
    static const interaction_func_t its[] = {
        NULL,
        NULL,
        door_interaction,
        NULL
    };

    if (result.pos.x <= 0 || result.pos.x >= map->len_x - 1)
        return;
    if (result.pos.y <= 0 || result.pos.y >= map->len_y - 1)
        return;
    if (result.map_value.type != DOOR || result.dist >= 100)
        return;
    sfRenderWindow_drawSprite(engine->window, spr, NULL);
    if (sfKeyboard_isKeyPressed(sfKeyE) && its[result.map_value.type]) {
        its[result.map_value.type](engine, result.pos);
    }
}

static void handle_objs(
    engine_t *engine,
    player_t *player,
    raycast_result_t *rays,
    wolf_map_t *map
)
{
    my_vec_t *enemies = fetch_enemies(engine);

    draw_objs(engine, player, &player->objs, rays);
    draw_objs(engine, player, &player->players, rays);
    draw_objs(engine, player, enemies, rays);
    handle_interaction(rays,
        player->renderer.interaction_sprite, engine, map);
}

void cast_player_rays(engine_t *engine, wolf_map_t *map, player_t *player)
{
    static raycast_result_t rays[(uint)WINDOW_WIDTH] = {0};
    float sa = player->dir.y;
    float ca = player->dir.x;
    float angle = player->renderer.camera.angle;
    float ray_angle = angle - FOV_DIV_2;
    raycast_t r = { .start = player->renderer.camera.pos };
    float correction;

    for (int i = 0; i < NUM_RAYS; i++) {
        r.direction.x = cosf(ray_angle);
        r.direction.y = sinf(ray_angle);
        cast_ray(map, r, rays + i);
        correction = rays[i].dist * (r.direction.x * ca + r.direction.y * sa);
        render_wall_column(player, rays[i], TS / correction * WWD2, i);
        ray_angle += ANGLE_STEP;
    }
    handle_objs(engine, player, rays, map);
}
