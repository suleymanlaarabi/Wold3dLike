/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "server.h"
#include <SFML/Network/TcpSocket.h>
#include <stdio.h>

static void add_new_client(
    server_t *server,
    sfTcpSocket *sock,
    uint id
)
{
    sfPacket* pk = sfPacket_create();
    client_player_t p = { id, {0.f, 0.f}, 0.f };

    sfTcpSocket_setBlocking(sock, sfFalse);
    my_vec_push(&server->clients, &sock);
    my_vec_push(&server->players, &p);
    sfSocketSelector_addTcpSocket(server->selector, sock);
    sfPacket_writeUint32(pk, id);
    if (sfTcpSocket_sendPacket(sock, pk) != sfSocketDone)
        printf("Warning: Failed to send player ID to client\n");
    sfPacket_destroy(pk);
    printf("New client connected: ID %u\n", id);
}

void handle_new_connections(server_t *s)
{
    sfTcpSocket *sock = NULL;

    if (sfSocketSelector_isTcpListenerReady(s->selector, s->listener))
        if (sfTcpListener_accept(s->listener, &sock) == sfSocketDone)
            add_new_client(s, sock, s->players.length);
        else
            sfTcpSocket_destroy(sock);
    else
        sfTcpSocket_destroy(sock);
}
