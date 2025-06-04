/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_SERVER_H_
    #define __WOLF_SERVER_H_
    #include "vec.h"
    #include <SFML/Network.h>
    #include <SFML/System.h>
    #include "engine.h"

typedef struct {
    uint id;
    sfVector2f pos;
    float angle;
} client_player_t;

typedef struct {
    my_vec_t clients;
    my_vec_t players;
    sfTcpListener *listener;
    sfSocketSelector *selector;
} server_t;

bool init_server(server_t *server);
int launch_server(engine_t *engine);
void handle_new_connections(server_t *server);
void handle_client_packets(server_t *server);

#endif
