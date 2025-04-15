/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "map.h"
#include "entity_kit.h"
#include <string.h>
#include <math.h>

void init_player(Player *player)
{
    player->x = 6 * TILE_SIZE;
    player->y = 6 * TILE_SIZE;
    player->angle = M_PI / 2;
}

bool is_wall(wolf_map_t *map, int x, int y)
{
    if (x < 0 || x >=  map->len_x || y < 0 || y >= map->len_y)
        return true;
    return map->map[y][x] != 0;
}

void update_player_position(wolf_map_t *map, Player *player)
{
    float next_x = player->x;
    float next_y = player->y;
    int map_x = 0;
    int map_y = 0;

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        next_x += cos(player->angle) * MOVE_SPEED;
        next_y += sin(player->angle) * MOVE_SPEED;
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        next_x -= cos(player->angle) * MOVE_SPEED;
        next_y -= sin(player->angle) * MOVE_SPEED;
    }
    map_x = (int)(next_x / TILE_SIZE);
    map_y = (int)(next_y / TILE_SIZE);
    if (!is_wall(map, map_x, map_y)) {
        player->x = next_x;
        player->y = next_y;
    }
}

void update_player_angle(Player *player)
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

void draw_floor_and_ceiling(sfRenderWindow *window)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    sfVector2f size = {WINDOW_WIDTH, WINDOW_HEIGHT / 2};

    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setPosition(rect, (sfVector2f){0, 0});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(100, 100, 100));
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_setPosition(rect, (sfVector2f){0, WINDOW_HEIGHT / 2});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(50, 50, 50));
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}

void render_wall_column(sfRenderWindow *window, int column, float wall_height, sfColor color)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    float wall_top = (WINDOW_HEIGHT / 2.0f) - (wall_height / 2.0f);

    if (wall_top < 0)
        wall_top = 0;
    sfRectangleShape_setSize(rect, (sfVector2f){1, wall_height});
    sfRectangleShape_setPosition(rect, (sfVector2f){column, wall_top});
    sfRectangleShape_setFillColor(rect, color);
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}

float cast_single_ray(wolf_map_t *map, Player player, float ray_angle, sfRenderWindow *window)
{
    float ray_x = player.x;
    float ray_y = player.y;
    float step = 1.0f;
    int map_x = 0;
    int map_y = 0;
    float dx = 0.0;
    float dy = 0.0;

    while (1) {
        ray_x += cos(ray_angle) * step;
        ray_y += sin(ray_angle) * step;
        map_x = ray_x / TILE_SIZE;
        map_y = ray_y / TILE_SIZE;
        if (is_wall(map, map_x, map_y))
            break;
    }
    dx = ray_x - player.x;
    dy = ray_y - player.y;
    return sqrtf(dx * dx + dy * dy);
}

void cast_all_rays(wolf_map_t *map, sfRenderWindow *window, Player player)
{
    float ray_angle = player.angle - (FOV / 2);
    float angle_step = FOV / NUM_RAYS;
    float dist = 0.0;
    float corrected = 0.0;
    float wall_height = 0.0;

    for (int i = 0; i < NUM_RAYS; i++) {
        dist = cast_single_ray(map, player, ray_angle, window);
        corrected = dist * cos(ray_angle - player.angle);
        wall_height = (TILE_SIZE / corrected) * (WINDOW_WIDTH / 2);
        render_wall_column(window, i, wall_height, sfColor_fromRGB(200, 0, 0));
        ray_angle += angle_step;
    }
}

void player_update(engine_t *engine, entity_t *player)
{
    update_player_angle((Player *)player->data);
    update_player_position(get_mapped_entity(engine, "map")->data, (Player *)player->data);
    draw_floor_and_ceiling(engine->window);
    cast_all_rays(((wolf_map_t *)(get_mapped_entity(engine, "map"))->data), engine->window, (*(Player *)player->data));
}

void game(engine_t *engine, scene_t *new)
{
    entity_t *map_xyentity = create_entity(my_vec_emplace(&new->entities), NULL);
    entity_t *player = create_entity(my_vec_emplace(&new->entities), &player_update);
    Player *player_date = (Player *)malloc(sizeof(Player));

    init_player(player_date);
    player->data = player_date;

    wolf_map_t map = {
        .len_x = 16,
        .len_y = 16,
        .map = malloc(sizeof(int *) * map.len_y)
    };
    static int map_data[16][16] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,0,0,1,1,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,1,1,1,1,1,1,0,0,0,0,1,1},
        {1,1,0,0,1,1,1,1,1,1,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,0,0,0,0,0,0,0,0,0,0,0,0,1,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0}
    };
    for (int i = 0; i < map.len_y; i++) {
        map.map[i] = map_data[i];
    }
    wolf_map_t *allocated_map = malloc(sizeof(wolf_map_t));
    memcpy(allocated_map, &map, sizeof(wolf_map_t));

    map_xyentity->data = allocated_map;

    map_entity(engine, map_xyentity, "map");

    map_xyentity->free_func = &free_wolf_map;

    for (size_t i = 0; i < map.len_x; i++) {
        for (size_t e = 0; e < map.len_y; e++) {
            printf("%d ", map.map[i][e]);
        }
        printf("\n");
    }

    // FACTORY(engine, new,
    //     factory_sprite("gun")
    // );
}
