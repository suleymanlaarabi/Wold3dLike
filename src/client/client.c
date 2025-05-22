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
#include <SFML/Network/Types.h>
#include <SFML/System.h>
#include <stdio.h>

static void free_client(protected_list_t *clients)
{
    sfTcpSocket_destroy(clients->socket);
    sfMutex_destroy(clients->mtx);
}

static int handle_error(
    client_t *client,
    protected_list_t *clients,
    client_player_t *cp,
    engine_t *engine
)
{
    if (!init_client(client)) {
        sfMutex_destroy(clients->mtx);
        puts("unable to connect with th server");
        return 1;
    }
    push_asset(&engine->asset_server, "clients", &clients, free_client);
    if (receive_id(client->socket, &cp->id) != 0) {
        sfMutex_destroy(clients->mtx);
        sfTcpSocket_destroy(client->socket);
        return 1;
    }
    return 0;
}

static void setup_clients(
    protected_list_t *clients,
    uint id,
    sfTcpSocket *socket
)
{
    my_vec_init(&clients->list, sizeof(client_player_t), 20);
    clients->connection_state = true;
    clients->id = id;
    clients->socket = socket;
}

int launch_client(engine_t *engine)
{
    player_t *player = get_mapped_entity(engine, "player")->data;
    protected_list_t clients = { .mtx = sfMutex_create(),
        .connection_state = false,
        .socket = NULL
    };
    client_t client;
    client_player_t cp = {0};

    push_asset(&engine->asset_server, "clients", NULL, NULL);
    if (handle_error(&client, &clients, &cp, engine))
        return -1;
    setup_clients(&clients, cp.id, client.socket);
    while (clients.connection_state) {
        cp.pos = player->renderer.camera.pos;
        send_player_packet(client.socket, cp);
        receive_and_print_players(client.socket, &clients);
        sfSleep(sfMilliseconds(33));
    }
    return 0;
}
