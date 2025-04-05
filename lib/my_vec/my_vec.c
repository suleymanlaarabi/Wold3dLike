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

bool my_vec_reserve(my_vec_t *vec, size_t min_capacity)
{
    size_t new_capacity = 0;
    void *new_data = NULL;

    if (min_capacity <= vec->capacity)
        return true;
    new_capacity = (vec->capacity == 0) ? 1 : vec->capacity;
    while (new_capacity < min_capacity)
        new_capacity *= 2;
    new_data = realloc(vec->data, new_capacity * vec->elem_size);
    vec->data = new_data;
    vec->capacity = new_capacity;
    return true;
}

void my_vec_init(my_vec_t *vec, size_t elem_size, size_t capacity)
{
    vec->data = NULL;
    vec->elem_size = elem_size;
    vec->length = 0;
    vec->capacity = 0;
    my_vec_reserve(vec, capacity);
}

void my_vec_free(my_vec_t *vec)
{
    free(vec->data);
    vec->data = NULL;
    vec->elem_size = 0;
    vec->length = 0;
    vec->capacity = 0;
}

bool my_vec_push(my_vec_t *vec, const void *element)
{
    size_t new_cap = 0;
    char *dest = NULL;

    if (vec->length == vec->capacity) {
        new_cap = (vec->capacity == 0) ? 1 : (vec->capacity * 2);
        my_vec_reserve(vec, new_cap);
    }
    dest = vec->data + vec->length * vec->elem_size;
    memcpy(dest, element, vec->elem_size);
    vec->length++;
    return true;
}

bool my_vec_pop(my_vec_t *vec, void *out_element)
{
    char *source = NULL;

    if (vec->length == 0)
        return false;
    vec->length--;
    if (out_element) {
        source = vec->data + vec->length * vec->elem_size;
        memcpy(out_element, source, vec->elem_size);
    }
    return true;
}
