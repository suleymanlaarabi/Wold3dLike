/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"

uint my_vec_index(my_vec_t *vec, void *p)
{
    uint index = (p - vec->data) / vec->elem_size;

    return index;
}
