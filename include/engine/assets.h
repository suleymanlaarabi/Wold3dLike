/*
** EPITECH PROJECT, 2024
** myworld
** File description:
** myworld program entry
*/

#ifndef __MY_ENGINE_ASSETS_H__
    #define __MY_ENGINE_ASSETS_H__
    #define TEXTURE_ENTRY(key, path) { #key, path }
    #include "engine/engine.h"
    #define RES_ENTRY const resource_entry_t textures[]
    #define TEXTURES_ARRAY(...) RES_ENTRY = { __VA_ARGS__, {NULL, NULL} }

typedef struct {
    const char *name;
    const char *path;
} resource_entry_t;

void add_textures(
    engine_t *engine,
    const resource_entry_t *ressources
);

#endif
