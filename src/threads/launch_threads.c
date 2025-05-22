/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "engine.h"
#include "client.h"
#include "wolf.h"
#include "server.h"
#include <SFML/System/Thread.h>
#include <stdio.h>

network_thread_t launch_network_threads(engine_t *engine, wolf_app_t app)
{
    network_thread_t threads = {
        .client = sfThread_create((void *) launch_client, engine),
        .server = sfThread_create((void *) launch_server, NULL)
    };

    if (app.is_server) {
        sfThread_launch(threads.server);
    }
    sfSleep((sfTime) {.microseconds = 1000});
    sfThread_launch(threads.client);
    sfSleep((sfTime) {.microseconds = 1000});
    return threads;
}
