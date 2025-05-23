/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Network.h>
#include <SFML/Network/TcpListener.h>
#include <SFML/Network/Types.h>
#include <SFML/System.h>
#include <stdio.h>
#include "engine.h"
#include "server.h"

static void process_server(server_t *server)
{
    handle_new_connections(server);
    handle_client_packets(server);
    if (!sfSocketSelector_wait(server->selector, sfMilliseconds(100)))
        return;
}

static void destroy_server(server_t *server)
{
    if (server->listener) {
        sfTcpListener_destroy(server->listener);
    }
    if (server->selector) {
        sfSocketSelector_destroy(server->selector);
    }
    my_vec_free(&server->clients);
    my_vec_free(&server->players);
}

int launch_server(engine_t *engine)
{
    server_t server = {0};

    if (!init_server(&server)) {
        puts("Impossible de demarrer le serveur");
        return -1;
    }
    push_asset(&engine->asset_server, "server", &server, destroy_server);
    while (1) {
        process_server(&server);
    }
    return 0;
}
