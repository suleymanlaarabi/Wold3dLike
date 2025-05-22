/*
** EPITECH PROJECT, 2024
** vec
** File description:
** source file
*/

#include "vec.h"
#include <stdlib.h>
#include <string.h>

void my_vec_free_allocated(my_vec_t *vec)
{
    my_vec_free(vec);
    free(vec);
}

void my_vec_free_allocated_in(my_vec_t *vec)
{
    void **array = vec->data;

    for (uint i = 0; i < vec->length; i++) {
        free(array[i]);
    }
    my_vec_free(vec);
    free(vec);
}

void my_vec_remove(my_vec_t *vec, size_t index)
{
    char *data = vec->data;
    size_t elem_size = vec->elem_size;

    if (index >= vec->length)
        return;
    if (index < vec->length - 1) {
        memmove(
            data + index * elem_size,
            data + (index + 1) * elem_size,
            (vec->length - index - 1) * elem_size
        );
    }
    vec->length--;
}

void my_vec_remove_fastp(my_vec_t *vec, void *p)
{
    uint index = (p - vec->data) / vec->elem_size;

    my_vec_remove_fast(vec, index);
}
