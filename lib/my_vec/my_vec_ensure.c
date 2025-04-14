/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"

bool my_vec_ensure_len(my_vec_t *vec, size_t len)
{
    if (vec->length >= len)
        return true;
    if (!my_vec_reserve(vec, len))
        return false;
    return true;
}
