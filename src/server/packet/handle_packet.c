/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "server.h"
#include <stdio.h>

static int handle_ready_client(server_t *server, size_t i, sfTcpSocket *client)
{
    sfPacket *in = sfPacket_create();
    int result = 1;

    if (sfTcpSocket_receivePacket(client, in) == sfSocketDone) {
        if (!process_client_packet(server, in)) {
            sfPacket_destroy(in);
            result = 0;
        }
    } else {
        handle_client_disconnect(server, i, client);
        sfPacket_destroy(in);
        result = 0;
    }
    sfPacket_destroy(in);
    return result;
}

void handle_client_packets(server_t *s)
{
    sfTcpSocket **array = s->clients.data;
    bool is_ready = 0;

    for (size_t i = 0; i < s->clients.length;) {
        is_ready = sfSocketSelector_isTcpSocketReady(s->selector, array[i]);
        if (is_ready && !handle_ready_client(s, i, array[i]))
            continue;
        i++;
    }
}
