/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "player.h"
#include "vec.h"
#include <SFML/Graphics.h>
#include <stdarg.h>

my_vec_t *get_player_objs(player_t *player)
{
    return &player->objs;
}
