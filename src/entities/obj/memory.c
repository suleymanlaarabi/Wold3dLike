/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "obj.h"

void free_enemies(my_vec_t *obj)
{
    wolf_obj_t *array = obj->data;


    for (uint i = 0; i < obj->length; i++) {
        sfSprite_destroy(array[i].spr);
    }
}

void free_enemies_alloc(my_vec_t *obj)
{
    wolf_obj_t *array = obj->data;

    for (uint i = 0; i < obj->length; i++) {
        sfSprite_destroy(array[i].spr);
    }
    my_vec_free_allocated(obj);
}
