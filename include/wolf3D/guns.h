/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** wolf3d source file
*/

#ifndef __WOLF_GUNS_H__
    #define __WOLF_GUNS_H__
    #include "player.h"

static const gun_t guns_config[] = {
    {
        .pos = {775, 600},
        .scale = {1, 1},
        .texture = "gun",
        .munitions = 10,
        .max_ammo = 10,
        .dammmage = 10,
        .sprite_sheet = {
            .transition = {
                .duration = 0.05,
                .start = 0,
                .end = 4,
                .loop = false,
            },
            .layout = {
                .size = {.x = 1550, .y = 1550},
                .cols = 5,
                .rows = 1,
                .padding = {0}
            },
            .index = 0
        }
    },
    {
        .pos = {575, 310},
        .scale = {4, 4},
        .max_ammo = 10,
        .texture = "pistole",
        .munitions = 10,
        .dammmage = 10,
        .sprite_sheet = {
            .transition = {
                .duration = 0.05,
                .start = 0,
                .end = 4,
                .loop = false,
            },
            .layout = {
                .size = {.x = 192, .y = 192},
                .cols = 6,
                .rows = 1,
                .padding = {0}
            },
            .index = 0
        }
    },
    {0}
};

#endif
