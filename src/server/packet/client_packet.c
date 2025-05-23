/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "server.h"
#include <stdio.h>

static void update_client_position(server_t *server, client_player_t cp)
{
    client_player_t *pl = my_vec_get_mut(&server->players, cp.id);

    pl->pos.x = cp.pos.x;
    pl->pos.y = cp.pos.y;
    pl->angle = cp.angle;
}

static void broadcast_positions(server_t *server)
{
    sfTcpSocket **array = server->clients.data;
    sfTcpSocket *target = NULL;
    sfPacket *out = NULL;
    client_player_t *op = NULL;

    for (size_t j = 0; j < server->clients.length; ++j) {
        target = array[j];
        out = sfPacket_create();
        sfPacket_writeUint32(out, server->players.length);
        for (size_t k = 0; k < server->players.length; ++k) {
            op = my_vec_get_mut(&server->players, k);
            sfPacket_writeUint32(out, k);
            sfPacket_writeFloat(out, op->pos.x);
            sfPacket_writeFloat(out, op->pos.y);
            sfPacket_writeFloat(out, op->angle);
        }
        if (sfTcpSocket_sendPacket(target, out) != sfSocketDone)
            printf("failed to send state to client %zu\n", j);
        sfPacket_destroy(out);
    }
}

int process_client_packet(
    server_t *server,
    sfPacket* in
)
{
    client_player_t cp = {
        .id = sfPacket_readUint32(in),
        .pos = {
            .x = sfPacket_readFloat(in),
            .y = sfPacket_readFloat(in)
        },
        .angle = sfPacket_readFloat(in)
    };

    if (cp.id >= server->players.length) {
        printf("Warning: received invalid ID %u\n", cp.id);
        return 0;
    }
    update_client_position(server, cp);
    broadcast_positions(server);
    return 1;
}
