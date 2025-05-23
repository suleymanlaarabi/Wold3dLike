/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "engine.h"
#include "factory.h"
#include "factory_update.h"
#include "obj.h"
#include "player.h"
#include "server.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/Sprite.h>
#include <SFML/Graphics/Types.h>
#include <SFML/System/Mutex.h>
#include <SFML/System/Types.h>
#include <SFML/System/Vector2.h>
#include <stdio.h>

static void setup_new_obj(
    my_vec_t *players,
    sfVector2f pos,
    sfSprite *spr
)
{
    wolf_obj_t *obj = my_vec_emplace(players);

    obj->scale = 8.;
    obj->enabled = true;
    obj->pos = pos;
    obj->spr = spr;
}

static void update_online_player(engine_t *engine, entity_t *entity)
{
    protected_list_t *clients = get_asset(engine, "clients");
    player_t *player = get_mapped_entity(engine, "player")->data;
    client_player_t *array = NULL;

    if (!clients)
        return;
    sfMutex_lock(clients->mtx);
    if (!clients->connection_state)
        return sfMutex_unlock(clients->mtx);
    my_vec_reserve(&player->players, clients->list.length);
    player->players.length = 0;
    array = clients->list.data;
    for (uint i = 0; i < clients->list.length; i++) {
        if (array[i].id == clients->id)
            continue;
        printf("id: %d, pos: x: %f, y: %f\n", array[i].id, array[i].pos.x, array[i].pos.y);
        setup_new_obj(&player->players, array[i].pos, entity->data);
    }
    sfMutex_unlock(clients->mtx);
}

void online_managers(engine_t *engine, scene_t *new)
{
    entity_t *entity = FACTORY(engine, new,
        factory_update((void *) update_online_player)
    );

    entity->data = sfSprite_create();
    entity->free_func = (void *) sfSprite_destroy;
    sfSprite_setTexture(entity->data, GET_TEXTURE(engine, heart), sfTrue);
}
