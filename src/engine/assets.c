/*
** EPITECH PROJECT, 2025
** myworld
** File description:
** source file
*/

#include "assets.h"
#include <SFML/Audio/Music.h>
#include <SFML/Audio/Types.h>
#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include <stdio.h>
#include <stdlib.h>
#include "engine.h"
#include "hashtable.h"

asset_server_t *create_asset_server(asset_server_t *server)
{
    server->textures = init_table(300, NULL);
    server->sounds = init_table(300, NULL);
    server->fonts = init_table(300, NULL);
    server->assets = init_table(300, NULL);
    return server;
}

void push_asset(
    asset_server_t *server,
    const char *id,
    void *element,
    void *free_func
)
{
    asset_entry_t entry = {
        .free_func = free_func,
        .value = element
    };

    ht_insert(server->assets, id, ALLOC_STRUCT(entry));
}

void *get_asset(
    engine_t *engine,
    char *id
)
{
    asset_entry_t *entry = ht_get(engine->asset_server.assets, id);

    if (!entry)
        return NULL;
    return entry->value;
}

static void free_entry(asset_entry_t *entry)
{
    if (entry->free_func)
        entry->free_func(entry->value);
    free(entry);
}

static void destroy_sound(sfMusic *music)
{
    sfMusic_stop(music);
    sfMusic_destroy(music);
}

void free_asset_server(asset_server_t *server)
{
    clear_hashtable_custom(server->assets, (void (*)(void *)) free_entry);
    clear_hashtable_custom(server->textures, (void (*)(void *)) sfTexture_destroy);
    clear_hashtable_custom(server->fonts, (void (*)(void *)) sfFont_destroy);
    clear_hashtable_custom(server->sounds, (void (*)(void *)) destroy_sound);
}
