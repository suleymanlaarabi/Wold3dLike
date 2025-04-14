/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d program entry
*/

#ifndef __MY_ENGINE_ASSETS_H__
    #define __MY_ENGINE_ASSETS_H__
    #include "engine.h"
    #define RES_ENTRY const resource_entry_t textures[]
    #define TEXTURES_ARRAY(...) RES_ENTRY = { __VA_ARGS__, {NULL, NULL} }


// Represent an entry of res can be added in the table
typedef struct {
    const char *name;
    const char *path;
} resource_entry_t;

void add_textures(
    struct engine_s *engine,
    const resource_entry_t *ressources
);

#endif
