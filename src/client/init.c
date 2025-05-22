/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include <SFML/Network.h>

bool init_client(client_t *client)
{
    sfTcpSocket* socket = sfTcpSocket_create();
    bool connection_result = false;

    sfTcpSocket_setBlocking(socket, sfTrue);
    connection_result = sfTcpSocket_connect(socket,
        sfIpAddress_fromString("127.0.0.1"), 4404, sfSeconds(2));
    if (connection_result != sfSocketDone) {
        sfTcpSocket_destroy(socket);
        return false;
    }
    client->socket = socket;
    return true;
}
