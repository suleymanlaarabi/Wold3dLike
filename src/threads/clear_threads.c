/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "wolf.h"
#include <SFML/System.h>

void clear_threads(network_thread_t *threads)
{
    if (threads->client)
        sfThread_destroy(threads->client);
    if (threads->server)
        sfThread_destroy(threads->server);
}
