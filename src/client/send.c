/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "server.h"

void send_player_packet(
    sfTcpSocket* socket,
    client_player_t cp
)
{
    sfPacket *sp = sfPacket_create();

    //printf("My ID = %d\n", cp.id);
    sfPacket_writeUint32(sp, cp.id);
    sfPacket_writeFloat(sp, cp.pos.x);
    sfPacket_writeFloat(sp, cp.pos.y);
    sfPacket_writeFloat(sp, cp.angle);
    sfTcpSocket_sendPacket(socket, sp);
    sfPacket_destroy(sp);
}
