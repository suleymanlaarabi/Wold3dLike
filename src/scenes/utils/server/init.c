/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "server.h"
#include <stdio.h>

bool init_server(server_t *server)
{
    sfTcpListener *listener = sfTcpListener_create();
    sfSocketSelector *selector = sfSocketSelector_create();
    bool conection_result = false;

    sfTcpListener_setBlocking(listener, sfFalse);
    conection_result = sfTcpListener_listen(
        listener, 4404, sfIpAddress_fromString("0.0.0.0"));
    if (conection_result != sfSocketDone) {
        printf("Failed to listen on port 4404\n");
        return false;
    }
    if (!selector || !listener)
        return false;
    sfSocketSelector_addTcpListener(selector, listener);
    my_vec_init(&server->clients, sizeof(sfTcpSocket *), 10);
    my_vec_init(&server->players, sizeof(client_player_t), 10);
    server->listener = listener;
    server->selector = selector;
    return true;
}
