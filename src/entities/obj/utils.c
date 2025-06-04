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
#include "obj.h"

my_vec_t *get_player_objs(player_t *player)
{
    return &player->objs;
}

int retreive_obj_from_id(my_vec_t *objs, uint id)
{
    int len = (int) objs->length;
    wolf_obj_t *array = objs->data;

    for (int i = 0; i < len; i++) {
        if (array[i].id == (uint)((ulong) id)) {
            return i;
        }
    }
    return false;
}
