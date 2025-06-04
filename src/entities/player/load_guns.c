/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "guns.h"
#include "vec.h"
#include "player.h"

void load_guns(
    my_vec_t *guns
)
{
    for (uint i = 0; guns_config[i].texture; i++) {
        my_vec_push(guns, &guns_config[i]);
    }
}
