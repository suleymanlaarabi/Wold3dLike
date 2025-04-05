/*
** EPITECH PROJECT, 2024
** secured
** File description:
** vec source file
*/

#include "include/vec.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void *my_vec_get_or_add(my_vec_t *vec, size_t i)
{
    size_t new_cap = 0;

    if (i >= vec->capacity) {
        new_cap = (vec->capacity == 0) ? 1 : vec->capacity;
        while (new_cap <= i)
            new_cap *= 2;
        my_vec_reserve(vec, new_cap);
    }
    if (i >= vec->length)
        vec->length = i + 1;
    return my_vec_get_mut(vec, i);
}

void *my_vec_emplace(my_vec_t *vec)
{
    char *dest = NULL;

    if (vec->length >= vec->capacity)
        my_vec_reserve(vec, (vec->capacity == 0) ? 1 : (vec->capacity * 2));
    dest = vec->data + vec->length * vec->elem_size;
    vec->length++;
    return dest;
}

bool my_vec_remove_fast(my_vec_t *vec, size_t index)
{
    char *base = vec->data;
    void *last_element = base + (vec->length - 1) * vec->elem_size;
    void *target = base + index * vec->elem_size;

    memcpy(target, last_element, vec->elem_size);
    vec->length--;
    return true;
}

const void *my_vec_get(const my_vec_t *vec, size_t i)
{
    if (i >= vec->length)
        return NULL;
    return vec->data + i * vec->elem_size;
}

void *my_vec_get_mut(my_vec_t *vec, size_t i)
{
    if (i >= vec->length)
        return NULL;
    return vec->data + i * vec->elem_size;
}
