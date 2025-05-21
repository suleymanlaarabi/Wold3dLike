/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "engine.h"
#include "player.h"
#include "server.h"
#include "vec.h"
#include <SFML/Network.h>
#include <SFML/System.h>
#include <SFML/System/Mutex.h>
#include <SFML/System/Types.h>
#include <stdio.h>

static void free_client(protected_list_t *clients)
{
    puts("ok");
    sfMutex_destroy(clients->mtx);
}

int launch_client(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;
    protected_list_t clients = {
        .mtx = sfMutex_create(),
        .connection_state = false
    };
    client_t client;
    client_player_t cp = {0};

    push_asset(&engine->asset_server, "clients", NULL, NULL);
    if (!init_client(&client)) {
        sfMutex_destroy(clients.mtx);
        puts("unable to connect with th server");
        return -1;
    }
    if (receive_id(client.socket, &cp.id) != 0) {
        sfMutex_destroy(clients.mtx);
        return 1;
    }
    clients.connection_state = true;
    clients.id = cp.id;
    sfTcpSocket_setBlocking(client.socket, sfFalse);
    push_asset(&engine->asset_server, "clients", &clients, free_client);
    my_vec_init(&clients.list, sizeof(client_player_t), 20);
    while (clients.connection_state) {
        cp.pos = player->renderer.camera.pos;
        send_player_packet(client.socket, cp);
        receive_and_print_players(client.socket, &clients);
        sfSleep(sfMilliseconds(33));
    }
    return 0;
}
