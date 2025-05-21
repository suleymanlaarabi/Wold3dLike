/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** source file
*/

#ifndef __WOLF_APP_H_
    #define __WOLF_APP_H_
    #include "engine.h"
#include <SFML/System/Types.h>
    #include <stdbool.h>

typedef struct {
    bool is_server;
} wolf_app_t;

void init_args(wolf_app_t *app, int argc, char **argv);
void insert_asset(engine_t *engine);

typedef struct {
    sfThread *server;
    sfThread *client;
} network_thread_t;

network_thread_t launch_network_threads(
    engine_t *engine,
    wolf_app_t app
);
void clear_threads(network_thread_t *threads);

#endif
