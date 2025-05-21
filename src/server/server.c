/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include <SFML/Network.h>
#include <SFML/System.h>
#include <stdio.h>
#include "server.h"

static void process_server(server_t *server)
{
    handle_new_connections(server);
    handle_client_packets(server);
    if (!sfSocketSelector_wait(server->selector, sfMilliseconds(100)))
        return;
}

int launch_server(void)
{
    server_t server;

    if (!init_server(&server)) {
        puts("Impossible de demarrer le serveur");
        return -1;
    }
    while (1) {
        process_server(&server);
    }
    return 0;
}
