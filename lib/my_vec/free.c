/*
** EPITECH PROJECT, 2024
** vec
** File description:
** source file
*/

#include "vec.h"
#include <stdlib.h>

void my_vec_free_allocated(my_vec_t *vec)
{
    my_vec_free(vec);
    free(vec);
}
