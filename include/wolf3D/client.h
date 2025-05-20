/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_CLIENT_H_
    #define __WOLF_CLIENT_H_
    #include "server.h"
    #include <SFML/Network.h>
    #include <stdbool.h>

int launch_client(void);
void receive_and_print_players(sfTcpSocket *socket);
int receive_id(sfTcpSocket *socket, unsigned int *id);
void send_player_packet(
    sfTcpSocket *socket,
    client_player_t cp
);

typedef struct {
    sfTcpSocket *socket;
} client_t;

bool init_client(client_t *client);

#endif
