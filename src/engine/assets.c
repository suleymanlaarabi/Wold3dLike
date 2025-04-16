/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include "assets.h"
#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include "engine.h"
#include <stdio.h>

asset_server_t *create_asset_server(asset_server_t *server)
{
    server->textures = init_table(300, NULL);
    server->sounds = init_table(300, NULL);
    server->fonts = init_table(300, NULL);
    return server;
}

void free_asset_server(asset_server_t *server)
{
    clear_hashtable_custom(server->textures,
        (void (*)(void *)) sfTexture_destroy);
    clear_hashtable_custom(server->fonts, (void (*)(void *)) sfFont_destroy);
    clear_hashtable_custom(server->sounds, (void (*)(void *)) sfMusic_destroy);
}
