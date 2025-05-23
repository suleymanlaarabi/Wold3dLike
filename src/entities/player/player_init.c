/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "camera.h"
#include "player.h"
#include "obj.h"
#include "vec.h"
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <math.h>

void init_world_renderer(
    world_renderer_t *renderer,
    engine_t *engine
)
{
    init_wall_renderer(engine, &renderer->wall_renderer);
    renderer->interaction_sprite = sfSprite_create();
    sfSprite_setTexture(renderer->interaction_sprite,
        GET_TEXTURE(engine, interact), sfTrue);
    sfSprite_setPosition(renderer->interaction_sprite,
        VECF(WINDOW_WIDTH_DIV_2 + 200, 900));
}

static void init_player_camera(camera_t *camera)
{
    camera->pos.x = 10.3 * TILE_SIZE;
    camera->pos.y = 10.3 * TILE_SIZE;
    camera->angle = M_PI / 2;
    camera->angle_y = 0;
}

static void init_player_inventory(player_inventory_t *inventory)
{
    *inventory = (player_inventory_t) {
        .ammo = 0,
        .life = 5,
        .light = 1.f,
        .light_enabled = 1,
        .current_gun = 0
    };
    my_vec_init(&inventory->guns, sizeof(gun_t), 10);
    load_guns(&inventory->guns);
}

player_t *init_player(engine_t *engine)
{
    player_t *player = malloc(sizeof(player_t));

    player->move_enabled = true;
    init_world_renderer(&player->renderer, engine);
    init_player_inventory(&player->inventory);
    init_player_camera(&player->renderer.camera);
    my_vec_init(&player->objs, sizeof(wolf_obj_t), 200);
    my_vec_init(&player->players, sizeof(wolf_obj_t), 200);
    return player;
}
