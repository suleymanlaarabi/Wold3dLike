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
#include <stdio.h>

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
    my_vec_reserve(&player->objs, clients->list.length);
    player->players.length = clients->list.length;
    array = clients->list.data;
    for (uint i = 0; i < clients->list.length; i++) {
        if (i == clients->id || array[i].id == clients->id)
            continue;
        wolf_obj_t *obj = my_vec_emplace(&player->players);
        obj->pos = array[i].pos;
        obj->spr = entity->data;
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
