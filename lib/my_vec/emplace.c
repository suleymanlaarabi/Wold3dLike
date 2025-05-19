/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"

bool my_vec_emplace_bulk(my_vec_t *vec, size_t count)
{
    my_vec_reserve(vec, vec->length + count);
    vec->length += count;
    return true;
}
