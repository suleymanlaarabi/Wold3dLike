/*
** EPITECH PROJECT, 2024
** wolf3d
** File description:
** source file
*/

#include "vec.h"
#include <stddef.h>

my_vec_t *new_vec(
    size_t element_size,
    size_t capacity
)
{
    my_vec_t *vec = malloc(sizeof(my_vec_t));

    my_vec_init(vec, element_size, capacity);
    return vec;
}
