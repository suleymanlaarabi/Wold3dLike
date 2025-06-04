/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_CLIENT_H_
    #define __WOLF_CLIENT_H_
    #include "engine.h"
    #include "server.h"
    #include "vec.h"
    #include <SFML/Network.h>
    #include <stdbool.h>

int launch_client(engine_t *engine);
int receive_id(sfTcpSocket *socket, unsigned int *id);
void send_player_packet(
    sfTcpSocket *socket,
    client_player_t cp
);

typedef struct {
    sfTcpSocket *socket;
} client_t;

typedef struct {
    uint id;
    sfMutex *mtx;
    my_vec_t list;
    bool connection_state;
    sfTcpSocket *socket;
} protected_list_t;

void receive_and_print_players(sfTcpSocket *socket, protected_list_t *list);
bool init_client(client_t *client);
void handle_client_disconnect(
    server_t *server,
    size_t client_index,
    sfTcpSocket* cs
);
int process_client_packet(
    server_t *server,
    sfPacket* in
);
#endif
