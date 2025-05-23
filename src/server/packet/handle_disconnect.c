/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include <stdio.h>

void handle_client_disconnect(
    server_t *server,
    size_t client_index,
    sfTcpSocket* cs
)
{
    printf("Client %ld disconnected or error occurred\n", client_index);
    sfSocketSelector_removeTcpSocket(server->selector, cs);
    sfTcpSocket_destroy(cs);
    my_vec_remove(&server->clients, client_index);
    my_vec_remove(&server->players, client_index);
}
