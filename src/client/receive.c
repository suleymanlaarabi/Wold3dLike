/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "client.h"
#include "server.h"
#include "vec.h"
#include <stdio.h>

int receive_id(sfTcpSocket *socket, unsigned int *id)
{
    sfPacket *p = sfPacket_create();

    if (sfTcpSocket_receivePacket(socket, p) != sfSocketDone) {
        sfPacket_destroy(p);
        return 1;
    }
    *id = sfPacket_readUint32(p);
    sfPacket_destroy(p);
    return 0;
}

void receive_and_print_players(sfTcpSocket *socket, protected_list_t *list)
{
    sfPacket *rp = sfPacket_create();
    client_player_t *cp = NULL;
    uint len = 0;

    while (sfTcpSocket_receivePacket(socket, rp) == sfSocketDone) {
        len = sfPacket_readUint32(rp);
        printf("len: %u\n", len);
        sfMutex_lock(list->mtx);
        my_vec_reserve(&list->list, list->list.length);
        list->list.length = len;
        for (unsigned int i = 0; i < len; i++) {
            cp = my_vec_get_mut(&list->list, i);
            cp->id = sfPacket_readUint32(rp);
            cp->pos.x = sfPacket_readFloat(rp);
            cp->pos.y = sfPacket_readFloat(rp);
            cp->angle = sfPacket_readFloat(rp);
        }
        sfMutex_unlock(list->mtx);
        sfPacket_clear(rp);
    }
    sfPacket_destroy(rp);
}
