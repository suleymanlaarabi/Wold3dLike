/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"
#include "player.h"

void load_guns(
    my_vec_t *guns
)
{
    my_vec_push(guns, &(gun_t) {
        .pos = {775, 600},
        .scale = {1, 1},
        .texture = "gun",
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
                .size = {.x = 1550, .y = 1550},
                .cols = 5,
                .rows = 1,
                .padding = {0}
            },
            .index = 0
        }
    });
    my_vec_push(guns, &(gun_t) {
        .pos = {775, 310},
        .scale = {4, 4},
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
    });
}
